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
    inline void mixagem(std::int32_t velocidadeLinear, std::int32_t velocidadeAngular, float percentualVelocidade) noexcept {
        // Marcha manual - Muda a velocidade angular de acordo com valores fixos da velocidade linear
        if (Parametros::marchaManual.load(std::memory_order_relaxed)) {
            if (velocidadeLinear > Parametros::limiteTrocaMarcha) {
                velocidadeAngular *= Parametros::segundaMarchaAngular;
            }

            else {
                velocidadeAngular *= Parametros::primeiraMarchaAngular;
            }
        }

        // Marcha automática - Varia a velocidade angular de acordo com a velocidade linear usando a interpolação linear (lerp)
        else if (Parametros::marchaAutomatica.load(std::memory_order_relaxed)) {
            velocidadeAngular *= std::lerp(1.f, 0.5f, (std::abs(velocidadeLinear) / static_cast<float>(HBridgePWM::getValorMaximoPotencia())));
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
        motorEsquerdo.setPotencia(static_cast<int32_t>(percentualVelocidade * velocidadeMotorEsquerdo));
        motorDireito.setPotencia(static_cast<int32_t>(percentualVelocidade * velocidadeMotorDireito));
    }

    inline void pararRobo() noexcept {
        motorDireito.freiar();
        motorEsquerdo.freiar();
    }
}