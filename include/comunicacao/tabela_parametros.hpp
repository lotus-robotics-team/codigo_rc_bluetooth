/**
 * @file tabela_parametros.hpp
 * @brief Tabela única com os parâmetros que o aplicativo pode ver, alterar e salvar
 *
 * @attention Para um parâmetro novo aparecer no aplicativo: declare ele no arquivo do robô e adicione uma linha em TABELA
 * @note Só o loop principal lê e altera os parâmetros. As outras tasks recebem uma cópia deles (Valores)
 */

#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string_view>
#include <type_traits>
#include <variant>

#include "eletronica/config.hpp"
#include "parametros/chihiro.hpp"
#include "parametros/hockey.hpp"

#include "esp_err.h"
#include "nvs.h"

namespace Parametros {
    /* ESTRUTURA DE UM PARÂMETRO */

    struct Parametro {
        const char* nome;
        const char* tipo; // categoria, para o aplicativo saber como mostrar
        std::variant<float*, std::int32_t*, std::int64_t*, std::atomic<bool>*> endereco; // o variant lembra para qual tipo está apontando
        float minimo;
        float maximo;

        [[nodiscard]] constexpr bool aceita(float valor) const noexcept {
            return valor >= minimo && valor <= maximo;
        }

        [[nodiscard]] float ler() const noexcept {
            return std::visit([](const auto* variavel) { return static_cast<float>(*variavel); }, endereco);
        }

        /// @note É const porque muda a variável apontada, e não a linha da tabela
        void escrever(float valor) const noexcept {
            std::visit([valor](auto* variavel) {
                using Tipo = std::remove_pointer_t<decltype(variavel)>;

                if constexpr (std::is_same_v<Tipo, std::atomic<bool>>) *variavel = (valor >= 0.5f);
                else *variavel = static_cast<Tipo>(valor);
            }, endereco);
        }
    };

    [[nodiscard]] constexpr Parametro percentual(const char* nome, float& variavel) noexcept {
        return {nome, "percentual", &variavel, 0.f, 1.f};
    }

    [[nodiscard]] constexpr Parametro booleano(const char* nome, std::atomic<bool>& variavel) noexcept {
        return {nome, "booleano", &variavel, 0.f, 1.f};
    }

    [[nodiscard]] constexpr Parametro velocidade(const char* nome, std::int32_t& variavel) noexcept {
        return {
            nome, "velocidade", &variavel,
            static_cast<float>(HBridgePWM::getValorMinimoPotencia()),
            static_cast<float>(HBridgePWM::getValorMaximoPotencia())
        };
    }

    [[nodiscard]] constexpr Parametro tempo(const char* nome, std::int64_t& variavel) noexcept {
        return {nome, "tempo", &variavel, 0.f, 100000.f}; // em milissegundos
    }

    /* TABELA */

    // O # transforma o nome da variável em texto, então o nome no aplicativo é sempre igual ao do código
    #define PERCENTUAL(variavel) percentual(#variavel, variavel)
    #define BOOLEANO(variavel)   booleano(#variavel, variavel)
    #define VELOCIDADE(variavel) velocidade(#variavel, variavel)
    #define TEMPO(variavel)      tempo(#variavel, variavel)

    inline constexpr std::array TABELA{
        PERCENTUAL(velocidadePadrao),
        PERCENTUAL(velocidadeAgressiva),
        PERCENTUAL(velocidadeToretto),

        BOOLEANO(marchaAutomatica),
        BOOLEANO(marchaManual),
        VELOCIDADE(limiteTrocaMarcha),
        PERCENTUAL(primeiraMarchaAngular),
        PERCENTUAL(segundaMarchaAngular),

        TEMPO(tempoFreioDeMao),
        TEMPO(tempoGiro45Horario),
        TEMPO(tempoGiro45AntiHorario),
        TEMPO(tempoGiro90Horario),
        TEMPO(tempoGiro90AntiHorario),
        TEMPO(tempoGiro180Horario),
        TEMPO(tempoGiro180AntiHorario),
        TEMPO(tempoFrenteZigZagHorario),
        TEMPO(tempoFrenteZigZagAntiHorario),
        TEMPO(tempoOrtogonalZigZagHorario),
        TEMPO(tempoOrtogonalZigZagAntiHorario),

        VELOCIDADE(velocidadeFrenteZigZagHorario),
        VELOCIDADE(velocidadeFrenteZigZagAntiHorario),
        VELOCIDADE(velocidadeOrtogonalZigZagHorario),
        VELOCIDADE(velocidadeOrtogonalZigZagAntiHorario)
    };

    #undef PERCENTUAL
    #undef BOOLEANO
    #undef VELOCIDADE
    #undef TEMPO

    /// @return O parâmetro com esse nome, ou nullptr se ele não existir
    [[nodiscard]] inline const Parametro* buscar(std::string_view nome) noexcept {
        const auto linha = std::ranges::find(TABELA, nome, &Parametro::nome);

        return linha == TABELA.end() ? nullptr : &*linha;
    }

    /* LEITURA E ALTERAÇÃO */

    using Valores = std::array<float, TABELA.size()>; // Cópia de todos os valores, na mesma ordem da tabela

    inline Valores padroes{}; // Valores escritos no código, guardados antes de aplicar os salvos

    [[nodiscard]] inline Valores lerTodos() noexcept {
        Valores valores{};
        std::ranges::transform(TABELA, valores.begin(), &Parametro::ler);

        return valores;
    }

    /// @return false se o valor estiver fora do limite (nada é alterado)
    [[nodiscard]] inline bool alterar(const Parametro& parametro, float valor) noexcept {
        if (!parametro.aceita(valor)) return false;

        parametro.escrever(valor);
        percentualVelocidade = velocidadePadrao; // volta para o modo padrão, senão o robô continuaria com a velocidade antiga

        return true;
    }

    inline void alterarTodos(const Valores& valores) noexcept {
        for (std::size_t i = 0; i < TABELA.size(); ++i) {
            static_cast<void>(alterar(TABELA[i], valores[i]));
        }
    }

    /// @brief Função para voltar aos valores do código
    inline void restaurar() noexcept {
        alterarTodos(padroes);
    }

    /* FLASH */

    namespace detail {
        constexpr const char* NAMESPACE_NVS = "parametros";
        constexpr const char* CHAVE_NVS     = "valores";

        /// @brief O que fica gravado na flash
        struct Gravacao {
            std::size_t assinatura;
            Valores valores;
        };

        /**
         * @brief Função para resumir em um número o robô, os nomes e os valores padrão
         * @note Se algum deles mudar no código, o número muda e os valores salvos são ignorados, assim eles nunca
         * escondem um padrão novo nem vão parar no parâmetro errado
         */
        [[nodiscard]] inline std::size_t calcularAssinatura() noexcept {
            std::size_t assinatura = std::hash<std::string_view>{}(nomeRobo);

            for (std::size_t i = 0; i < TABELA.size(); ++i) {
                assinatura = assinatura * 31 + std::hash<std::string_view>{}(TABELA[i].nome);
                assinatura = assinatura * 31 + std::hash<float>{}(padroes[i]);
            }

            return assinatura;
        }
    }

    /**
     * @brief Função para aplicar os parâmetros salvos, se houver
     * @attention Chamar uma vez, depois de iniciar a NVS
     */
    inline void carregar() noexcept {
        padroes = lerTodos();

        nvs_handle_t nvs;
        if (nvs_open(detail::NAMESPACE_NVS, NVS_READONLY, &nvs) != ESP_OK) return; // nada salvo ainda

        detail::Gravacao gravacao{};
        std::size_t tamanho = sizeof(gravacao);
        const esp_err_t erro = nvs_get_blob(nvs, detail::CHAVE_NVS, &gravacao, &tamanho);
        nvs_close(nvs);

        if (erro != ESP_OK || tamanho != sizeof(gravacao)) return;
        if (gravacao.assinatura != detail::calcularAssinatura()) return; // salvos por outra versão do código

        alterarTodos(gravacao.valores);
    }

    /**
     * @brief Função para salvar os parâmetros atuais na flash
     * @attention Gravar na flash para os dois núcleos por alguns instantes, só com robo desarmado
     */
    [[nodiscard]] inline bool salvar() noexcept {
        nvs_handle_t nvs;
        if (nvs_open(detail::NAMESPACE_NVS, NVS_READWRITE, &nvs) != ESP_OK) return false;

        const detail::Gravacao gravacao{detail::calcularAssinatura(), lerTodos()};
        const bool salvou = nvs_set_blob(nvs, detail::CHAVE_NVS, &gravacao, sizeof(gravacao)) == ESP_OK && nvs_commit(nvs) == ESP_OK;
        nvs_close(nvs);

        return salvou;
    }
}