/**
 * @file modo_config.hpp
 * @brief Modo de configuração (ativado por PS + Share): liga o Wi-Fi e conversa com o aplicativo
 *
 * @note Núcleo 1: o loop principal chama atualizar() e salvarDadosTelemetria(), ele é o único que mexe nos parâmetros e nunca espera pela rede
 * @note Núcleo 0: a task_config e o servidor cuidam da rede. No loop principal, eles só trocam cópias por filas
 * @note Nada é criado no boot
 */

#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <string_view>

#include "comunicacao/mensagens.hpp"
#include "comunicacao/servidor.hpp"
#include "comunicacao/wifi.hpp"
#include "controle.hpp"
#include "eletronica/config.hpp"
#include "comunicacao/tabela_parametros.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_timer.h"

class ModoConfig {
    private:
        static constexpr const char* TAG = "modo_config";

        static constexpr TickType_t PERIODO_ENVIO = pdMS_TO_TICKS(50); // 20 envios por segundo
        static constexpr std::size_t TAMANHO_MENSAGEM = 4096;          // cabe a lista completa de parâmetros

        using LinhaLog = std::array<char, 128>;

        inline static std::atomic<bool> ativado{false};

        // Loop principal -> task_config
        inline static QueueHandle_t filaTelemetria = nullptr; // 1 posição: sempre a mais nova
        inline static QueueHandle_t filaValores    = nullptr; // 1 posição: sempre a mais nova
        inline static QueueHandle_t filaRespostas  = nullptr;

        // Servidor -> loop principal
        inline static QueueHandle_t filaPedidos = nullptr;

        // Qualquer task -> task_config
        inline static QueueHandle_t filaLogs = nullptr;
        inline static std::atomic<std::uint32_t> logsPerdidos{0};
        inline static vprintf_like_t imprimirNaSerial = nullptr;

        // Usadas apenas pelo loop principal
        inline static Debouncing<> debounceModo;
        inline static bool armadoAnterior = false;
        inline static std::int64_t inicioCiclo = 0;
        inline static std::uint32_t maiorCiclo = 0;

        /* LOOP PRINCIPAL (núcleo 1) */

        /// @brief Liga o modo ou, se ele já estiver ligado, reinicia o robô para sair dele
        static void alternar() noexcept {
            // Se o modo estiver ativado, reinicia o esp para desativar 
            // O modo é desativado pelo restart por causa da limpeza das pilhas de memória e desativação do wifi corretamente
            if (ModoConfig::ativo()) {
                motorEsquerdo.freiar();
                motorDireito.freiar();
                esp_restart();
            }

            // Cria as filas
            ModoConfig::filaTelemetria = xQueueCreate(1, sizeof(Mensagens::Telemetria));
            ModoConfig::filaValores    = xQueueCreate(1, sizeof(Parametros::Valores));
            ModoConfig::filaRespostas  = xQueueCreate(8, sizeof(Mensagens::Resultado));
            ModoConfig::filaPedidos    = xQueueCreate(8, sizeof(Mensagens::Pedido));
            ModoConfig::filaLogs       = xQueueCreate(16, sizeof(LinhaLog));

            const bool filasCriadas = 
                ModoConfig::filaTelemetria && ModoConfig::filaValores && ModoConfig::filaRespostas && ModoConfig::filaPedidos && ModoConfig::filaLogs;

            // Se uma das filas não foi criada ou a task não ter sido criado reseta o ESP por segurança para evitar itens quebrados na memória
            if (!filasCriadas || xTaskCreatePinnedToCore(taskConfig, "task_config", 8192, nullptr, 2, nullptr, 0) != pdPASS) {
                ESP_LOGE(TAG, "Problema com a criação de filas ou task config, provável falta de memória");
                esp_restart();
            }

            ModoConfig::ativado.store(true, std::memory_order_relaxed);

            Controle::mudarCor(255, 255, 0);
            Controle::vibrar(400, 200);
        }

        static void responder(Mensagens::Resultado resultado) noexcept {
            xQueueSend(ModoConfig::filaRespostas, &resultado, 0);
        }

        static void atender(const Mensagens::Pedido& pedido, bool roboArmado) noexcept {
            using enum Mensagens::Comando;
            using enum Mensagens::Resultado;

            if (roboArmado && pedido.comando != LISTAR) {
                ModoConfig::responder(ROBO_ARMADO);
                return;
            }

            switch (pedido.comando) {
                case LISTAR:
                    break;

                case ALTERAR:
                    ModoConfig::responder(Parametros::alterar(*pedido.parametro, pedido.valor) ? OK : FORA_DO_LIMITE);
                    ESP_LOGI(TAG, "%s = %g", pedido.parametro->nome, static_cast<double>(pedido.valor));
                    break;

                case SALVAR:
                    ModoConfig::responder(Parametros::salvar() ? OK : FALHA_AO_SALVAR);
                    break;

                case RESTAURAR:
                    Parametros::restaurar();
                    ModoConfig::responder(OK);
                    break;
            }

            const Parametros::Valores valores = Parametros::lerTodos();
            xQueueOverwrite(ModoConfig::filaValores, &valores); // o aplicativo sempre recebe os valores que estão valendo
        }

        /* REDE (núcleo 0) */

        /// @brief Recebe um texto do aplicativo (task do servidor) e repassa ao loop principal
        static void receber(std::string_view texto) noexcept {
            Mensagens::Pedido pedido{};
            Mensagens::Resultado resultado = Mensagens::lerPedido(texto, pedido);

            if (resultado == Mensagens::Resultado::OK && xQueueSend(ModoConfig::filaPedidos, &pedido, 0) != pdTRUE) {
                resultado = Mensagens::Resultado::OCUPADO;
            }

            if (resultado != Mensagens::Resultado::OK) responder(resultado); // se deu certo, quem responde é o loop principal
        }

        /// @brief Copia cada log para o aplicativo sem nunca esperar, e continua imprimindo na serial
        static int capturarLog(const char* formato, va_list argumentos) noexcept {
            LinhaLog linha;

            va_list copia;
            va_copy(copia, argumentos);
            std::vsnprintf(linha.data(), linha.size(), formato, copia);
            va_end(copia);

            if (xQueueSend(ModoConfig::filaLogs, &linha, 0) != pdTRUE) logsPerdidos.fetch_add(1, std::memory_order_relaxed);

            return ModoConfig::imprimirNaSerial(formato, argumentos);
        }

        [[nodiscard]] static const char* motivoReinicio() noexcept {
            switch (esp_reset_reason()) {
                case ESP_RST_POWERON:  return "energia ligada";
                case ESP_RST_BROWNOUT: return "queda de tensao";
                case ESP_RST_PANIC:    return "erro no codigo";
                case ESP_RST_INT_WDT:
                case ESP_RST_TASK_WDT:
                case ESP_RST_WDT:      return "travamento (watchdog)";
                case ESP_RST_SW:       return "reinicio pelo codigo";
                default:               return "outro";
            }
        }

        [[nodiscard]] static Mensagens::Sistema lerSistema() noexcept {
            return {
                .tempoExecucaoSistemaMs          = static_cast<std::uint32_t>(esp_timer_get_time() / 1000),
                .maiorIntervaloPacotesControleMs = Controle::consumirMaiorIntervalo(),
                .memoriaLivre                    = esp_get_free_heap_size(),
                .menorMemoriaLivre               = esp_get_minimum_free_heap_size(),
                .logsPerdidos                    = logsPerdidos.load(std::memory_order_relaxed),
                .percentualBateriaControle       = Controle::getBateria()
            };
        }

        static void taskConfig(void* /*parametros*/) noexcept {
            ModoConfig::imprimirNaSerial = esp_log_set_vprintf(&vprintf);
            esp_log_set_vprintf(capturarLog);

            if (WiFi::iniciar() != ESP_OK || Servidor::iniciar(receber) != ESP_OK) {
                ESP_LOGE(TAG, "O Wi-Fi não iniciou. PS + Share reinicia o robô");
                Controle::mudarCor(255, 0, 0);
                vTaskDelete(nullptr);
            }

            std::array<char, ModoConfig::TAMANHO_MENSAGEM> buffer;

            const auto enviar = [&buffer](auto escrever, const auto&... dados) {
                Mensagens::Texto texto{buffer.data(), buffer.size()};
                escrever(texto, dados...);
                Servidor::enviar(texto.pronto());
            };

            while (true) {
                vTaskDelay(ModoConfig::PERIODO_ENVIO);

                if (Servidor::conectouAgora()) {
                    xQueueReset(ModoConfig::filaRespostas);                // respostas de uma conexão anterior
                    static_cast<void>(Controle::consumirMaiorIntervalo()); // recomeça a medida do controle

                    enviar(Mensagens::escreverInfo, motivoReinicio());

                    const Mensagens::Pedido listar{Mensagens::Comando::LISTAR};
                    xQueueSend(ModoConfig::filaPedidos, &listar, 0);
                }

                if (!Servidor::conectado()) continue;

                if (Mensagens::Resultado resultado; xQueueReceive(ModoConfig::filaRespostas, &resultado, 0) == pdTRUE) {
                    enviar(Mensagens::escreverResposta, resultado);
                }

                if (Parametros::Valores valores; xQueueReceive(ModoConfig::filaValores, &valores, 0) == pdTRUE) {
                    enviar(Mensagens::escreverParametros, valores);
                }

                if (Mensagens::Telemetria telemetria; xQueueReceive(ModoConfig::filaTelemetria, &telemetria, 0) == pdTRUE) {
                    enviar(Mensagens::escreverTelemetria, telemetria, lerSistema());
                }

                LinhaLog linha;
                for (int i = 0; i < 4 && xQueueReceive(ModoConfig::filaLogs, &linha, 0) == pdTRUE; ++i) { // no máximo 4 por vez, para não atrasar a telemetria
                    enviar(Mensagens::escreverLog, std::string_view{linha.data()});
                }
            }
        }

    public:
        ModoConfig() = delete; // sem objetos

        /**
         * @brief Método para ler a variável atômica que diz se o modo está ativo ou não
         * @return true para ativado, false para desativado
         */
        [[nodiscard]] static bool ativo() noexcept {
            return ativado.load(std::memory_order_relaxed);
        }

        /**
         * @brief Função para tratar o botão do modo e os pedidos do aplicativo
         * @attention Chamar em todo ciclo do loop principal, mesmo com o robô armado, se o botão só fosse lido
         * desarmado, segurar PS + Share na partida e desarmar em seguida ligaria o Wi-Fi
         */
        static void atualizar(const Estados& comando) noexcept {
            if (ModoConfig::debounceModo.apertado(comando.modoConfig) && !comando.roboArmado) alternar();

            if (!ativo()) return;

            ModoConfig::inicioCiclo = esp_timer_get_time();

            if (comando.roboArmado != ModoConfig::armadoAnterior) {
                ESP_LOGI(TAG, "Robô %s", comando.roboArmado ? "roboArmado" : "desarmado");
                ModoConfig::armadoAnterior = comando.roboArmado;
            }

            Mensagens::Pedido pedido;
            while (xQueueReceive(ModoConfig::filaPedidos, &pedido, 0) == pdTRUE) {
                ModoConfig::atender(pedido, comando.roboArmado);
            }
        }

        /**
         * @brief Método que deixa a telemetria mais atual pronta para o envio sem espera
         * @param estadosRobo Struct com os estados do robô no instante que a função é chamada
         */
        static void salvarDadosTelemetria(const Estados& estadosRobo) noexcept {
            if (!ModoConfig::ativo()) return;

            if (uxQueueMessagesWaiting(ModoConfig::filaTelemetria) == 0) {
                ModoConfig::maiorCiclo = 0; // se não houver mensagem na fila de telemetria reseta o ciclo
            }
            ModoConfig::maiorCiclo = std::max(ModoConfig::maiorCiclo, static_cast<std::uint32_t>(esp_timer_get_time() - ModoConfig::inicioCiclo));

            const Mensagens::Telemetria telemetria = {
                .velocidadeMotorEsquerdo = motorEsquerdo.getPotencia(),
                .velocidadeMotorDireito  = motorDireito.getPotencia(),
                .velocidadeLinear        = estadosRobo.velocidadeLinear,
                .velocidadeAngular       = estadosRobo.velocidadeAngular,
                .tempoCicloLoopUs        = ModoConfig::maiorCiclo,
                .percentualVelocidade    = Parametros::percentualVelocidade,
                .roboArmado              = estadosRobo.roboArmado,
                .controleSemSinal        = Controle::semSinal(),
                .invertidoEsquerdo       = motorEsquerdo.getInversao(),
                .invertidoDireito        = motorDireito.getInversao()
            };

            xQueueOverwrite(ModoConfig::filaTelemetria, &telemetria);
        }
};
