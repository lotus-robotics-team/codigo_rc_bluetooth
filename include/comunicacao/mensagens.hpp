/**
 * @file mensagens.hpp
 * @brief Formato das mensagens JSON trocadas com o aplicativo
 */

#pragma once

#include <algorithm>
#include <cinttypes>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <string_view>

#include "comunicacao/tabela_parametros.hpp"

#include <cJSON.h>

namespace Mensagens {
    // Mensagens do robô para o aplicativo

    /// @brief Telemetria completa do robô preenchida pelo loop
    struct Telemetria {
        std::int32_t velocidadeMotorEsquerdo;
        std::int32_t velocidadeMotorDireito;
        std::int32_t velocidadeLinear;
        std::int32_t velocidadeAngular;
        std::uint32_t tempoCicloLoopUs;
        float percentualVelocidade;
        bool roboArmado;
        bool controleSemSinal;
        bool invertidoEsquerdo;
        bool invertidoDireito;
    };

    /// @brief Dados do ESP
    struct Sistema {
        std::uint32_t tempoExecucaoSistemaMs;
        std::uint32_t maiorIntervaloPacotesControleMs;
        std::uint32_t memoriaLivre;
        std::uint32_t menorMemoriaLivre;
        std::uint32_t logsPerdidos;
        int percentualBateriaControle;
    };

    // Mensagens do aplicativo para o robô

    enum class Comando : std::uint8_t {
        LISTAR,
        ALTERAR,
        SALVAR,
        RESTAURAR
    };

    enum class Resultado : std::uint8_t {
        OK,
        JSON_INVALIDO,
        COMANDO_DESCONHECIDO,
        PARAMETRO_DESCONHECIDO,
        FORA_DO_LIMITE,
        ROBO_ARMADO,
        FALHA_AO_SALVAR,
        OCUPADO
    };

    struct Pedido {
        Comando comando;
        const Parametros::Parametro* parametro = nullptr; // usado apenas em alterar
        float valor = 0.f;
    };

    [[nodiscard]] constexpr const char* descrever(Resultado resultado) noexcept {
        switch (resultado) {
            case Resultado::OK:                     return "ok";
            case Resultado::JSON_INVALIDO:          return "json invalido";
            case Resultado::COMANDO_DESCONHECIDO:   return "comando desconhecido";
            case Resultado::PARAMETRO_DESCONHECIDO: return "parametro desconhecido";
            case Resultado::FORA_DO_LIMITE:         return "valor fora do limite";
            case Resultado::ROBO_ARMADO:            return "desarme o robo primeiro";
            case Resultado::FALHA_AO_SALVAR:        return "falha ao salvar";
            case Resultado::OCUPADO:                return "ocupado, tente de novo";
        }

        return "";
    }

    /// @brief Montador de texto em um buffer fixo, que nunca escreve além do fim
    class Texto {
        private:
            char* const inicio;
            const std::size_t capacidade;
            std::size_t tamanho = 0;
            bool verificadorTamanho = true;

        public:
            Texto(char* buffer, std::size_t capacidadeBuffer) noexcept : inicio(buffer), capacidade(capacidadeBuffer) {}

            [[gnu::format(printf, 2, 3)]] void escrever(const char* formato, ...) noexcept {
                if (!verificadorTamanho) return;

                va_list argumentos;
                va_start(argumentos, formato);
                const int escritos = std::vsnprintf(inicio + tamanho, capacidade - tamanho, formato, argumentos);
                va_end(argumentos);

                verificadorTamanho = escritos >= 0 && static_cast<std::size_t>(escritos) < capacidade - tamanho;
                if (verificadorTamanho) tamanho += static_cast<std::size_t>(escritos);
            }

            /// @brief Escreve um texto qualquer dentro de aspas JSON, trocando por '?' o que não for UTF-8 válido para não derrubar a conexão
            void escreverEscapado(std::string_view texto) noexcept {
                for (std::size_t i = 0; i < texto.size();) {
                    const auto byte = static_cast<std::uint8_t>(texto[i]);

                    if (byte == '"' || byte == '\\') escrever("\\%c", byte);
                    else if (byte < 0x20) escrever("\\u%04x", byte);
                    else if (byte < 0x80) escrever("%c", byte);

                    else {
                        const std::size_t bytes = (byte >= 0xC2 && byte <= 0xDF) ? 2 : (byte >= 0xE1 && byte <= 0xEC) ? 3 : 0; // cobre todos os acentos
                        const std::string_view letra = texto.substr(i, bytes);
                        const bool valida = bytes != 0 && letra.size() == bytes
                            && std::ranges::all_of(letra.substr(1), [](char c) { return (static_cast<std::uint8_t>(c) & 0xC0) == 0x80; });

                        if (valida) {
                            escrever("%.*s", static_cast<int>(bytes), letra.data());
                            i += bytes;
                            continue;
                        }

                        escrever("?");
                    }

                    ++i;
                }
            }

            /// @return O texto pronto, ou vazio se não coube no buffer
            [[nodiscard]] std::string_view pronto() const noexcept {
                return verificadorTamanho ? std::string_view{inicio, tamanho} : std::string_view{};
            }
    };

    [[nodiscard]] constexpr const char* booleano(bool valor) noexcept {
        return valor ? "true" : "false";
    }

    inline void escreverInfo(Texto& texto, const char* motivoReinicio) noexcept {
        texto.escrever(R"({"tipo":"info","versao":1,"robo":"%s","reinicio":"%s"})", Parametros::nomeRobo, motivoReinicio);
    }

    inline void escreverTelemetria(Texto& texto, const Telemetria& t, const Sistema& s) noexcept {
        texto.escrever(R"({"tipo":"telemetria","tempoExecucaoSistemaMs":%)" PRIu32 R"(,"roboArmado":%s,"controleSemSinal":%s)", s.tempoExecucaoSistemaMs, booleano(t.roboArmado), booleano(t.controleSemSinal));
        texto.escrever(R"(,"velocidadeMotorEsquerdo":%)" PRId32 R"(,"velocidadeMotorDireito":%)" PRId32, t.velocidadeMotorEsquerdo, t.velocidadeMotorDireito);
        texto.escrever(R"(,"invertidoEsquerdo":%s,"invertidoDireito":%s)", booleano(t.invertidoEsquerdo), booleano(t.invertidoDireito));
        texto.escrever(R"(,"velocidadeLinear":%)" PRId32 R"(,"velocidadeAngular":%)" PRId32, t.velocidadeLinear, t.velocidadeAngular);
        texto.escrever(R"(,"percentualVelocidade":%.4g,"tempoCicloLoopUs":%)" PRIu32, static_cast<double>(t.percentualVelocidade), t.tempoCicloLoopUs);
        texto.escrever(R"(,"maiorIntervaloPacotesControleMs":%)" PRIu32 R"(,"percentualBateriaControle":%d)", s.maiorIntervaloPacotesControleMs, s.percentualBateriaControle);
        texto.escrever(R"(,"memoriaLivre":%)" PRIu32 R"(,"menorMemoriaLivre":%)" PRIu32 R"(,"logsPerdidos":%)" PRIu32 "}", s.memoriaLivre, s.menorMemoriaLivre, s.logsPerdidos);
    }

    inline void escreverParametros(Texto& texto, const Parametros::Valores& valores) noexcept {
        texto.escrever(R"({"tipo":"parametros","itens":[)");

        for (std::size_t i = 0; i < valores.size(); ++i) {
            const Parametros::Parametro& parametro = Parametros::TABELA[i];

            texto.escrever(
                R"(%s{"nome":"%s","tipo":"%s","valor":%.4g,"padrao":%.4g,"min":%g,"max":%g})",
                i == 0 ? "" : ",", parametro.nome, parametro.tipo,
                static_cast<double>(valores[i]), static_cast<double>(Parametros::padroes[i]),
                static_cast<double>(parametro.minimo), static_cast<double>(parametro.maximo)
            );
        }

        texto.escrever("]}");
    }

    inline void escreverResposta(Texto& texto, Resultado resultado) noexcept {
        texto.escrever(R"({"tipo":"resposta","ok":%s,"mensagem":"%s"})", booleano(resultado == Resultado::OK), descrever(resultado));
    }

    inline void escreverLog(Texto& texto, std::string_view linha) noexcept {
        while (!linha.empty() && (linha.back() == '\n' || linha.back() == '\r')) linha.remove_suffix(1);

        texto.escrever(R"({"tipo":"log","texto":")");
        texto.escreverEscapado(linha);
        texto.escrever("\"}");
    }

    /**
     * @brief Função para ler um pedido do aplicativo, já conferindo nome e limites
     * @param json Texto recebido
     * @param pedido Onde guardar o pedido, preenchido apenas se o retorno for OK
     */
    [[nodiscard]] inline Resultado lerPedido(std::string_view json, Pedido& pedido) noexcept {
        // Nenhum pedido tem listas ou objetos internos, evita que o cJSON, que é recursivo, estoure a pilha da task
        if (json.contains('[') || std::ranges::count(json, '{') != 1) return Resultado::JSON_INVALIDO;

        const std::unique_ptr<cJSON, decltype(&cJSON_Delete)> raiz(cJSON_ParseWithLength(json.data(), json.size()), &cJSON_Delete);

        const char* const tipo = cJSON_GetStringValue(cJSON_GetObjectItemCaseSensitive(raiz.get(), "tipo"));
        if (tipo == nullptr) return Resultado::JSON_INVALIDO;

        const std::string_view comando = tipo;

        if (comando == "listar")    { pedido = {Comando::LISTAR};    return Resultado::OK; }
        if (comando == "salvar")    { pedido = {Comando::SALVAR};    return Resultado::OK; }
        if (comando == "restaurar") { pedido = {Comando::RESTAURAR}; return Resultado::OK; }
        if (comando != "alterar") return Resultado::COMANDO_DESCONHECIDO;

        const char* const nome = cJSON_GetStringValue(cJSON_GetObjectItemCaseSensitive(raiz.get(), "nome"));
        const cJSON* const valor = cJSON_GetObjectItemCaseSensitive(raiz.get(), "valor");
        if (nome == nullptr || !(cJSON_IsNumber(valor) || cJSON_IsBool(valor))) return Resultado::JSON_INVALIDO;

        const Parametros::Parametro* const parametro = Parametros::buscar(nome);
        if (parametro == nullptr) return Resultado::PARAMETRO_DESCONHECIDO;

        const float novo = cJSON_IsBool(valor) ? (cJSON_IsTrue(valor) ? 1.f : 0.f) : static_cast<float>(valor->valuedouble);
        if (!parametro->aceita(novo)) return Resultado::FORA_DO_LIMITE;

        pedido = {Comando::ALTERAR, parametro, novo};
        return Resultado::OK;
    }
}