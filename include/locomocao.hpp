/**
 * @file locomocao.hpp
 * @brief Este arquivo contém os códigos necessários para controlar a locomação do robô
 */

#pragma once

#include <cstdint>
#include <cmath>
#include <algorithm>
#include <atomic>

#include "eletronica/config.hpp"
#include "controle.hpp"
#include "parametros/chihiro.hpp"
#include "parametros/hockey.hpp"

namespace Locomocao {
    // itens internos da locomoção
    namespace detail {
        /**
         * @brief Função para escalar um valor de acordo com um fator com conversão explícita
         * 
         * @param valor Valor a ser escalado (int32_t -- velocidade)
         * @param fator Fator de escala (float -- percentual)
         *
         * @return Valor escalado (int32_t -- velocidade)
         */
        auto escalar = [](std::int32_t valor, float fator) noexcept {
            return static_cast<std::int32_t>(static_cast<float>(valor) * fator);
        };
    }

    /**
     * @brief Função para realizar a mixagem dos sinais de velocidade linear e angular e enviar aos motores
     * 
     * @param velocidadeLinear Velocidade linear do robô (int32_t)
     * @param velocidadeAngular Velocidade angular do robô (int32_t)
     * @param percentualVelocidade Percentual de velocidade a ser aplicado aos motores (float)
     */
    inline void mixagem(std::int32_t velocidadeLinear, std::int32_t velocidadeAngular, float percentualVelocidade) noexcept {
        // Marcha manual - Muda a velocidade angular de acordo com valores fixos da velocidade linear
        if (Parametros::marchaManual.load(std::memory_order_relaxed)) {
            if (velocidadeLinear > Parametros::limiteTrocaMarcha) {
                velocidadeAngular = detail::escalar(velocidadeAngular, Parametros::segundaMarchaAngular);
            }

            else {
                velocidadeAngular = detail::escalar(velocidadeAngular, Parametros::primeiraMarchaAngular);
            }
        }

        // Marcha automática - Varia a velocidade angular de acordo com a velocidade linear usando a interpolação linear (lerp)
        else if (Parametros::marchaAutomatica.load(std::memory_order_relaxed)) {
            float proporcao = static_cast<float>(std::abs(velocidadeLinear)) / static_cast<float>(HBridgePWM::getValorMaximoPotencia());
            velocidadeAngular = detail::escalar(velocidadeAngular, std::lerp(1.f, 0.5f, proporcao));
        }

        // Mixagem simples - Lógica diferencial para controlar a locomação do robô
        std::int32_t velocidadeMotorEsquerdo = velocidadeLinear + velocidadeAngular;
        std::int32_t velocidadeMotorDireito  = velocidadeLinear - velocidadeAngular;

        // Arcade drive normalizado - Limita a velocidade dos motores e mantém proporção entre eles
        std::int32_t maiorVelocidade = std::max(std::abs(velocidadeMotorEsquerdo), std::abs(velocidadeMotorDireito));

        if (maiorVelocidade > HBridgePWM::getValorMaximoPotencia()) {
            velocidadeMotorEsquerdo = (velocidadeMotorEsquerdo * HBridgePWM::getValorMaximoPotencia()) / maiorVelocidade;
            velocidadeMotorDireito  = (velocidadeMotorDireito * HBridgePWM::getValorMaximoPotencia()) / maiorVelocidade;
        }

        // Finalmente envia a potência aos motores
        motorEsquerdo.setPotencia(detail::escalar(velocidadeMotorEsquerdo, percentualVelocidade));
        motorDireito.setPotencia(detail::escalar(velocidadeMotorDireito, percentualVelocidade));
    }
    
    /// @brief Função para parar o robô imediatamente, freiando ambos os motores
    inline void pararRobo() noexcept {
        motorDireito.freiar();
        motorEsquerdo.freiar();
    }
}