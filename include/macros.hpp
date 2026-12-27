#pragma once

#include <cstdint>
#include <cmath>

#include "eletronica/config.hpp"
#include "parametros/chihiro.hpp"
#include "parametros/hockey.hpp"
#include "controle.hpp"
#include "comunicacao/modo_config.hpp"

#include <esp_timer.h>

/**
 * @brief Classe estática que contém macros pré-programadas para realizar movimentos específicos no robô
 */
class Macros {
    private:
        static bool delay(std::int64_t tempo) noexcept {
            tempo *= 1000;
            const std::int64_t tempoAtual = esp_timer_get_time();

            while (esp_timer_get_time() - tempoAtual <= tempo) {
                const Estados comando = Controle::getEstados();

                ModoConfig::salvarDadosTelemetria(comando); // Mantém a telemetria viva durante os macros

                if (!comando.roboArmado || Controle::semSinal()) {
                    motorDireito.freiar();
                    motorEsquerdo.freiar();
                    return true; // Interrompe o delay se o robô estiver desarmado ou sem sinal do controle
                }

                if ((std::abs(Controle::getVelocidadeLinear()) > 0) || (std::abs(Controle::getVelocidadeAngular()) > 0)) {
                    return true; // Interrompe o delay se houver entrada do controle
                }

                vTaskDelay(pdMS_TO_TICKS(1));
            }

            return false; // Delay concluído sem interrupção
        }

        /**
         * @brief Função para freiar os motores por um tempo determinado, normalmente usado na
         * troca de movimentos, freiando os motores por um tempo curto para fazer a troca de direção dos motores
         */
        static void freioDeMao() noexcept {
            motorEsquerdo.freiar();
            motorDireito.freiar();

            if (delay(Parametros::tempoFreioDeMao)) {
                return;
            }
        }

        /**
         * @brief Macro para girar o robô no próprio eixo
         * 
         * @param sentidoHorario Se verdadeiro, gira no sentido horário; caso contrário, gira no sentido anti-horário
         * @param tempo Tempo em milissegundos para o giro
         */
        static void giro(bool sentidoHorario, std::int64_t tempo) noexcept {
            if (sentidoHorario) {
                motorEsquerdo.setPotencia(motorEsquerdo.getValorMaximoPotencia());
                motorDireito.setPotencia(motorDireito.getValorMinimoPotencia());
            }

            else {
                motorEsquerdo.setPotencia(motorEsquerdo.getValorMinimoPotencia());
                motorDireito.setPotencia(motorDireito.getValorMaximoPotencia());
            }

            if (delay(tempo)) {
                return;
            }

            freioDeMao();
        }

    public:
        /**
         * @brief Macro para mover o robô para frente com uma velocidade específica
         * 
         * @param velocidade Valor da velocidade, limitado de 0 até o valor máximo
         */
        static void fullFrente(int32_t velocidade) noexcept {
            velocidade = std::clamp(velocidade, static_cast<int32_t>(0), HBridgePWM::getValorMaximoPotencia());

            motorEsquerdo.setPotencia(velocidade);
            motorDireito.setPotencia(velocidade);
        }

        /**
         * @brief Macro para realizar um movimento em zigzag no sentido horário
         */
        static void zigZagHorario() noexcept {
            giro(false, Parametros::tempoGiro45AntiHorario);

            motorEsquerdo.setPotencia(Parametros::velocidadeFrenteZigZagHorario);
            motorDireito.setPotencia(Parametros::velocidadeFrenteZigZagHorario);

            if (delay(Parametros::tempoFrenteZigZagHorario)) {
                return;
            }

            freioDeMao();

            giro(true, Parametros::tempoGiro90Horario);

            motorEsquerdo.setPotencia(Parametros::velocidadeOrtogonalZigZagHorario);
            motorDireito.setPotencia(Parametros::velocidadeOrtogonalZigZagHorario);

            if (delay(Parametros::tempoOrtogonalZigZagHorario)) {
                return;
            }
        }

        /**
         * @brief Macro para realizar um movimento em zigzag no sentido anti-horário
         */
        static void zigZagAntiHorario() noexcept {
            giro(true, Parametros::tempoGiro45Horario);

            motorEsquerdo.setPotencia(Parametros::velocidadeFrenteZigZagAntiHorario);
            motorDireito.setPotencia(Parametros::velocidadeFrenteZigZagAntiHorario);

            if (delay(Parametros::tempoFrenteZigZagAntiHorario)) {
                return;
            }

            freioDeMao();

            giro(false, Parametros::tempoGiro90AntiHorario);

            motorEsquerdo.setPotencia(Parametros::velocidadeOrtogonalZigZagAntiHorario);
            motorDireito.setPotencia(Parametros::velocidadeOrtogonalZigZagAntiHorario);

            if (delay(Parametros::tempoOrtogonalZigZagAntiHorario)) {
                return;
            }
        }
};