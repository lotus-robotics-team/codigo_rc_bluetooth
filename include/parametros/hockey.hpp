#ifdef HOCKEY

#pragma once

#include <cstdint>
#include <atomic>

namespace Parametros {
    #ifdef ANA
        constexpr float velocidadePadrao = 0.8f;
        constexpr float velocidadeAgressiva = 1.f;
        constexpr float velocidadeToretto = 0.55f;

        /* MACROS */
        constexpr std::uint64_t tempoFreioDeMao = 60;

        std::atomic<bool> marchaAutomatica{true}; // Variável para marcha automática -- variação linear de acordo com a velocidade
        std::atomic<bool> marchaManual{false}; // Variável para marcha manual -- variação de ajuste fixo
        constexpr std::int32_t limiteTrocaMarcha = 400; // A partir dessa velocidade o robô vai trocar o valor da velocidade angular pela marcha manual (se true)
        constexpr float primeiraMarchaAngular = 0.9f; // Valor que multiplica a velocidade angular quando o robô está na primeira marcha
        constexpr float segundaMarchaAngular = 0.8f; // Valor que multiplica a velocidade angular quando o robô está na segunda marcha

        constexpr std::uint64_t tempoGiro45Horario      = 45;
        constexpr std::uint64_t tempoGiro45AntiHorario  = 45;
        constexpr std::uint64_t tempoGiro90Horario      = 80;
        constexpr std::uint64_t tempoGiro90AntiHorario  = 80;
        constexpr std::uint64_t tempoGiro180Horario     = 200;
        constexpr std::uint64_t tempoGiro180AntiHorario = 200;

        constexpr std::uint64_t tempoFrenteZigZagHorario     = 100;
        constexpr std::uint64_t tempoFrenteZigZagAntiHorario = 40;
        constexpr std::uint64_t tempoOrtogonalZigZagHorario  = 120;
        constexpr std::uint64_t tempoOrtogonalZigZagAntiHorario = 120;

    #elif defined FROES
        constexpr float velocidadePadrao = 0.8f;
        constexpr float velocidadeAgressiva = 1.f;
        constexpr float velocidadeToretto = 0.55f;

        /* MACROS */
        constexpr std::uint64_t tempoFreioDeMao = 60;

        std::atomic<bool> marchaAutomatica{true}; // Variável para marcha automática -- variação linear de acordo com a velocidade
        std::atomic<bool> marchaManual{false}; // Variável para marcha manual -- variação de ajuste fixo
        constexpr std::int32_t limiteTrocaMarcha = 400; // A partir dessa velocidade o robô vai trocar o valor da velocidade angular pela marcha manual (se true)
        constexpr float primeiraMarchaAngular = 0.9f; // Valor que multiplica a velocidade angular quando o robô está na primeira marcha
        constexpr float segundaMarchaAngular = 0.8f; // Valor que multiplica a velocidade angular quando o robô está na segunda marcha

        constexpr std::uint64_t tempoGiro45Horario      = 50;
        constexpr std::uint64_t tempoGiro45AntiHorario  = 50;
        constexpr std::uint64_t tempoGiro90Horario      = 100;
        constexpr std::uint64_t tempoGiro90AntiHorario  = 100;
        constexpr std::uint64_t tempoGiro180Horario     = 200;
        constexpr std::uint64_t tempoGiro180AntiHorario = 200;

        constexpr std::uint64_t tempoFrenteZigZagHorario     = 100;
        constexpr std::uint64_t tempoFrenteZigZagAntiHorario = 100;
        constexpr std::uint64_t tempoOrtogonalZigZagHorario  = 120;
        constexpr std::uint64_t tempoOrtogonalZigZagAntiHorario = 120;

    #elif defined CERQUEIRA
        constexpr float velocidadePadrao = 0.8f;
        constexpr float velocidadeAgressiva = 1.f;
        constexpr float velocidadeToretto = 0.55f;

        /* MACROS */
        constexpr std::uint64_t tempoFreioDeMao = 60;

        std::atomic<bool> marchaAutomatica{true}; // Variável para marcha automática -- variação linear de acordo com a velocidade
        std::atomic<bool> marchaManual{false}; // Variável para marcha manual -- variação de ajuste fixo
        constexpr std::int32_t limiteTrocaMarcha = 400; // A partir dessa velocidade o robô vai trocar o valor da velocidade angular pela marcha manual (se true)
        constexpr float primeiraMarchaAngular = 0.9f; // Valor que multiplica a velocidade angular quando o robô está na primeira marcha
        constexpr float segundaMarchaAngular = 0.8f; // Valor que multiplica a velocidade angular quando o robô está na segunda marcha

        constexpr std::uint64_t tempoGiro45Horario      = 50;
        constexpr std::uint64_t tempoGiro45AntiHorario  = 50;
        constexpr std::uint64_t tempoGiro90Horario      = 100;
        constexpr std::uint64_t tempoGiro90AntiHorario  = 100;
        constexpr std::uint64_t tempoGiro180Horario     = 200;
        constexpr std::uint64_t tempoGiro180AntiHorario = 200;

        constexpr std::uint64_t tempoFrenteZigZagHorario     = 100;
        constexpr std::uint64_t tempoFrenteZigZagAntiHorario = 100;
        constexpr std::uint64_t tempoOrtogonalZigZagHorario  = 120;
        constexpr std::uint64_t tempoOrtogonalZigZagAntiHorario = 120;

    #else // default

        constexpr float velocidadePadrao = 0.8f;
        constexpr float velocidadeAgressiva = 1.f;
        constexpr float velocidadeToretto = 0.55f;

        /* MACROS */
        constexpr std::uint64_t tempoFreioDeMao = 60;

        std::atomic<bool> marchaAutomatica{true}; // Variável para marcha automática -- variação linear de acordo com a velocidade
        std::atomic<bool> marchaManual{false}; // Variável para marcha manual -- variação de ajuste fixo
        constexpr std::int32_t limiteTrocaMarcha = 400; // A partir dessa velocidade o robô vai trocar o valor da velocidade angular pela marcha manual (se true)
        constexpr float primeiraMarchaAngular = 0.9f; // Valor que multiplica a velocidade angular quando o robô está na primeira marcha
        constexpr float segundaMarchaAngular = 0.8f; // Valor que multiplica a velocidade angular quando o robô está na segunda marcha

        constexpr std::uint64_t tempoGiro45Horario      = 50;
        constexpr std::uint64_t tempoGiro45AntiHorario  = 50;
        constexpr std::uint64_t tempoGiro90Horario      = 100;
        constexpr std::uint64_t tempoGiro90AntiHorario  = 100;
        constexpr std::uint64_t tempoGiro180Horario     = 200;
        constexpr std::uint64_t tempoGiro180AntiHorario = 200;

        constexpr std::uint64_t tempoFrenteZigZagHorario     = 100;
        constexpr std::uint64_t tempoFrenteZigZagAntiHorario = 100;
        constexpr std::uint64_t tempoOrtogonalZigZagHorario  = 120;
        constexpr std::uint64_t tempoOrtogonalZigZagAntiHorario = 120;

    #endif // Condicional ANA || FROES || CERQUEIRA || default

    float percentualVelocidade = velocidadePadrao;
}
#endif // HOCKEY