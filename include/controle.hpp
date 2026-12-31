/**
 * @file controle.hpp
 * @brief Este arquivo contém o código para o controle
 */

#pragma once

#include <cmath>
#include <cstdint>
#include <atomic>

#include <uni.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_log.h"

struct Estados {
    bool roboArmado = false;

    std::int32_t velocidadeLinear = 0;  // Eixo Y do analógico direito
    std::int32_t velocidadeAngular = 0; // Eixo X do analógico esquerdo

    std::int32_t fullFrente = 0; // R2 - Vai para frente até a velocidade máxima, no analógico só vai até a velocidade padrão ou agressiva

    bool modoAgressivo = false;     // Select - Muda a porcentagem que multiplica a potencia enviada para o motor pelo analógico
    bool modoToretto = false;

    bool zigZagAntiHorario = false; // X + R1
    bool zigZagHorario = false;     // X + L1

    bool inverterMotorDireito = false;
    bool inverterMotorEsquerdo = false;

    bool modoConfig = false; // PS + Share
};

namespace Botao {
    constexpr uint16_t CROSS     = BUTTON_A;
    constexpr uint16_t BOLA      = BUTTON_B;
    constexpr uint16_t QUADRADO  = BUTTON_X;
    constexpr uint16_t TRIANGULO = BUTTON_Y;

    constexpr uint16_t CIMA     = DPAD_UP;
    constexpr uint16_t BAIXO    = DPAD_DOWN;
    constexpr uint16_t DIREITA  = DPAD_RIGHT;
    constexpr uint16_t ESQUERDA = DPAD_LEFT;

    constexpr uint16_t L1 = BUTTON_SHOULDER_L;
    constexpr uint16_t R1 = BUTTON_SHOULDER_R;

    constexpr uint8_t SELECT = MISC_BUTTON_BACK;
    constexpr uint8_t PS_    = MISC_BUTTON_SYSTEM;
}

class Controle {
    friend class Bluetooth;

    private:
        /// @note Todas funções privadas desta classe devem ser chamadas apenas pela task do bluetooth, caso contrário podem ocorrer problemas de concorrência

        inline static Estados estadosControle;

        inline static SemaphoreHandle_t mutexControle = nullptr; // Mutex para proteger o acesso aos estados do controle

        inline static uni_hid_device_t* controleAtivo = nullptr; // Ponteiro para o controle ativo, nullptr se não houver nenhum

        // Variáveis atômicas para comunicação entre a task do bluetooth e o loop principal
        inline static std::atomic<std::uint32_t> mudançaCor{0};
        inline static std::atomic<std::uint32_t> vibracao{0};
        inline static std::atomic<TickType_t> ultimoPacote{0};

        static constexpr std::uint32_t PEDIDO = 1U << 24; // Bit 24 indica que é um pedido para mudar a cor do controle

        // Informações do controle para a telemetria
        inline static std::atomic<std::uint8_t> bateria{UNI_CONTROLLER_BATTERY_NOT_AVAILABLE};
        inline static std::atomic<TickType_t> maiorIntervalo{0}; // Maior tempo entre dois pacotes

        static constexpr TickType_t TEMPO_SEM_SINAL = pdMS_TO_TICKS(500); // 500ms sem receber nada é considerado sem sinal

        inline static TaskHandle_t taskRobo = nullptr; // Handle da task que será avisada a cada pacote recebido do controle

        /**
         * @brief Função para processar a entrada do controle e atualizar os estados do robô
         * @param gamepad Ponteiro para a estrutura uni_gamepad_t que contém os dados do controle
         */
        static void processarEntrada(uni_gamepad_t* gamepad) noexcept {
            if (!gamepad || !mutexControle) return;

            // Leitura dos eixos do analógico de -512 a 511
            int32_t analogicoDireitoEixoY  = -gamepad->axis_ry; // invertido para ser frente +511 e para trás -512
            int32_t analogicoEsquerdoEixoX = gamepad->axis_x;   // direita será +511 e para esquerda -512

            // Aplicando a zona morta
            if (std::abs(analogicoDireitoEixoY) < DEADZONE) analogicoDireitoEixoY = 0;
            if (std::abs(analogicoEsquerdoEixoX) < DEADZONE) analogicoEsquerdoEixoX = 0;

            analogicoDireitoEixoY  = static_cast<int32_t>((analogicoDireitoEixoY * 1000) / 512);
            analogicoEsquerdoEixoX = static_cast<int32_t>((analogicoEsquerdoEixoX * 1000) / 512);

            bool crossApertado = (gamepad->buttons & Botao::CROSS) != 0;
            bool bolaApertado = (gamepad->buttons & Botao::BOLA) != 0;
            // bool quadradoApertado = (gamepad->buttons & Botao::QUADRADO) != 0;
            bool trianguloApertado = (gamepad->buttons & Botao::TRIANGULO) != 0;

            // bool cimaApertado = (gamepad->buttons & Botao::CIMA) != 0;
            // bool baixoApertado = (gamepad->buttons & Botao::BAIXO) != 0;
            bool direitaApertado = (gamepad->buttons & Botao::DIREITA) != 0;
            bool esquerdaApertado = (gamepad->buttons & Botao::ESQUERDA) != 0;

            bool selectApertado = (gamepad->misc_buttons & Botao::SELECT) != 0;
            bool psApertado = (gamepad->misc_buttons & Botao::PS_) != 0;

            bool l1Apertado = (gamepad->buttons & Botao::L1) != 0;
            bool r1Apertado = (gamepad->buttons & Botao::R1) != 0;

            int32_t gatilhoR2 = gamepad->throttle; // valor de 0 a 1023
            gatilhoR2 = static_cast<int32_t>((gatilhoR2 * 1000) / 1023);
            if (std::abs(gatilhoR2) < 120) gatilhoR2 = 0;

            if (xSemaphoreTake(mutexControle, 0) == pdTRUE) { // tenta pegar o mutex sem bloquear
                if (psApertado && bolaApertado) {
                    estadosControle.roboArmado = true;
                }

                else if (psApertado && trianguloApertado) {
                    estadosControle.roboArmado = false;
                }

                estadosControle.velocidadeLinear = analogicoDireitoEixoY;
                estadosControle.velocidadeAngular = analogicoEsquerdoEixoX;

                estadosControle.fullFrente = gatilhoR2;

                estadosControle.modoAgressivo = (selectApertado && !psApertado);
                estadosControle.modoToretto   = (l1Apertado && !crossApertado); // !crossApertado como flag temporária por causa do zigZag (modoToretto ativava pelo zigzag)

                estadosControle.zigZagAntiHorario = (crossApertado && r1Apertado);
                estadosControle.zigZagHorario     = (crossApertado && l1Apertado);

                estadosControle.inverterMotorDireito = (psApertado && direitaApertado);
                estadosControle.inverterMotorEsquerdo = (psApertado && esquerdaApertado);

                estadosControle.modoConfig    = (selectApertado && psApertado);

                xSemaphoreGive(mutexControle); // libera o mutex
            }
        }

        /// @brief Função para atender os pedidos de mudança de cor e vibração do controle
        static void atenderPedidos() noexcept {
            const std::uint32_t cor = mudançaCor.exchange(0, std::memory_order_relaxed); // Lê e já limpa o pedido
            const std::uint32_t tipoVibracao = vibracao.exchange(0, std::memory_order_relaxed);

            if (cor != 0 && controleAtivo->report_parser.set_lightbar_color != nullptr) {
                controleAtivo->report_parser.set_lightbar_color(
                    controleAtivo,
                    static_cast<std::uint8_t>(cor >> 16), // vermelho
                    static_cast<std::uint8_t>(cor >> 8),  // verde
                    static_cast<std::uint8_t>(cor)        // azul
                );
            }

            if (tipoVibracao != 0 && controleAtivo->report_parser.play_dual_rumble != nullptr) {
                controleAtivo->report_parser.play_dual_rumble(
                    controleAtivo,
                    0,                                              // sem atraso para começar
                    static_cast<std::uint16_t>(tipoVibracao >> 16), // duração
                    0,                                              // motor fraco desligado
                    static_cast<std::uint8_t>(tipoVibracao)         // força do motor forte
                );
            }
        }

        /// @brief Função para forçar o desarme do robô em caso de desconexão
        static void forceDesarme() noexcept {
            if (!mutexControle) return;

            if (xSemaphoreTake(mutexControle, pdMS_TO_TICKS(5)) == pdTRUE) {
                estadosControle = Estados{};
                xSemaphoreGive(mutexControle);
            }
        }

        /**
         * @brief Função para conectar um novo controle, substituindo o antigo se houver
         * @param novo Ponteiro para o novo controle
         * @return true se a conexão foi bem sucedida, false caso contrário
         */
        [[nodiscard]] static bool conectar(uni_hid_device_t* novo) noexcept {
            if (controleAtivo != nullptr) return false;

            controleAtivo = novo;
            ultimoPacote.store(xTaskGetTickCount(), std::memory_order_relaxed);

            /// @todo se o controle se desconectar no modoconfig e eu conectar ele de novo ele fico com a cor do modo partida, não é possível usar a verificação da classe do ModoConfig aqui por causa de declaração de escopo, resolver isso dps
            mudarCor(0, 255, 0);  // Verde para desarmado no modo partida
            vibrar(300, 128);

            return true;
        }

        /**
         * @brief Função para desconectar o controle ativo, se houver
         * @param antigo Ponteiro para o controle a ser desconectado
         * @return true se a desconexão foi bem sucedida, false caso contrário
         */
        [[nodiscard]] static bool desconectar(const uni_hid_device_t* antigo) noexcept {
            if (antigo == nullptr || antigo != controleAtivo) return false;

            controleAtivo = nullptr;
            forceDesarme();

            return true;
        }

        /**
         * @brief Função para receber um pacote de dados do controle
         * @param origem Ponteiro para o controle que enviou o pacote
         * @param pacote Ponteiro para o pacote de dados recebido
         */
        static void receberPacote(const uni_hid_device_t* origem, uni_controller_t* pacote) noexcept {
            if (origem == nullptr || origem != controleAtivo || pacote == nullptr) return;

            if (pacote->klass != UNI_CONTROLLER_CLASS_GAMEPAD) return;

            const TickType_t agora = xTaskGetTickCount();
            const TickType_t intervalo = agora - ultimoPacote.load(std::memory_order_relaxed);
            if (intervalo > maiorIntervalo.load(std::memory_order_relaxed)) maiorIntervalo.store(intervalo, std::memory_order_relaxed);

            ultimoPacote.store(agora, std::memory_order_relaxed);
            bateria.store(pacote->battery, std::memory_order_relaxed);

            processarEntrada(&pacote->gamepad);
            xTaskNotifyGive(taskRobo); // Notifica a task do robô que há novos dados do controle
            atenderPedidos();
        }

    public:
        Controle() = delete; // sem objetos

        static constexpr uint8_t DEADZONE = 50; // Valor da zona morta para os eixos analógicos

        /// @brief Função para inicializar o mutex do controle
        static void init() noexcept {
            if (mutexControle == nullptr) {
                mutexControle = xSemaphoreCreateMutex();
            }

            taskRobo = xTaskGetCurrentTaskHandle(); // Salva o handle da task atual para notificações dos pacotes
        }

        /**
         * @brief Função para obter os estados atuais do controle
         * @return Uma cópia da estrutura Estados com os estados atuais do controle
         */
        static Estados getEstados() noexcept {
            Estados copiaEstadosControle;

            if (mutexControle && xSemaphoreTake(mutexControle, portMAX_DELAY) == pdTRUE) { // Espera até conseguir ler
                copiaEstadosControle = estadosControle; // Cópia dos dados atuais
                xSemaphoreGive(mutexControle);
            }

            return copiaEstadosControle;
        }

        /**
         * @brief Função para obter a velocidade linear do robô
         * @return A velocidade linear atual do robô
         */
        static int32_t getVelocidadeLinear() noexcept {
            return estadosControle.velocidadeLinear;
        }

        /**
         * @brief Função para obter a velocidade angular do robô
         * @return A velocidade angular atual do robô
         */
        static int32_t getVelocidadeAngular() noexcept {
            return estadosControle.velocidadeAngular;
        }

        /**
         * @brief Método para mudar a cor do controle conectado
         * @param r Valor do vermelho (0-255)
         * @param g Valor do verde (0-255)
         * @param b Valor do azul (0-255)
         */
        static void mudarCor(std::uint8_t r, std::uint8_t g, std::uint8_t b) noexcept {
            mudançaCor.store(PEDIDO | (std::uint32_t{r} << 16) | (std::uint32_t{g} << 8) | std::uint32_t{b}, std::memory_order_relaxed);
        }
        
        /// @return Bateria do controle em %, ou -1 se ele não informou
        [[nodiscard]] static int getBateria() noexcept {
            const int valor = static_cast<int>(bateria.load(std::memory_order_relaxed));

            return valor == UNI_CONTROLLER_BATTERY_NOT_AVAILABLE ? -1 : (valor  * 100) / UNI_CONTROLLER_BATTERY_FULL;
        }

        /// @return Maior tempo entre dois pacotes do controle, em ms, desde a última chamada
        [[nodiscard]] static std::uint32_t consumirMaiorIntervalo() noexcept {
            return pdTICKS_TO_MS(maiorIntervalo.exchange(0, std::memory_order_relaxed));
        }

        /**
         * @brief Método para vibrar o controle conectado
         * @param duracao Duração da vibração em milissegundos
         * @param forca Força da vibração (0-255)
         */
        static void vibrar(std::uint16_t duracao, std::uint8_t forca) noexcept {
            vibracao.store((std::uint32_t{duracao} << 16) | std::uint32_t{forca}, std::memory_order_relaxed);
        }

        /**
         * @brief Método para verificar se há sinal do controle conectado
         * @return true se não houver sinal, false caso contrário
         */
        [[nodiscard]] static bool semSinal() noexcept {
            const TickType_t ultimo = ultimoPacote.load(std::memory_order_relaxed); // pega o último pacote recebido

            return (xTaskGetTickCount() - ultimo) > TEMPO_SEM_SINAL;
        }

        /// @brief Dorme até chegar um pacote ou até 10ms
        static void esperarPacote() noexcept {
            ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(10));
        }
};

/**
 * @brief Classe para debouncing de botões
 * @tparam T Tipo do estado do botão (bool, int, etc.)
 */
template <typename T = bool>
class Debouncing {
    private:
        T estadoAnterior{};

    public:
        bool apertado(T estadoAtual) noexcept {
            bool debounce = estadoAtual && !estadoAnterior;
            estadoAnterior = estadoAtual;

            return debounce;
        }
};