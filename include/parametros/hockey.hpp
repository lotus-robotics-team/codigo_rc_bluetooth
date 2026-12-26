#ifdef HOCKEY

#pragma once

#include <cstdint>
#include <atomic>

namespace Parametros {
    #ifdef ANA
        constexpr const char* nomeRobo = "Hockey-Ana";

        inline float velocidadePadrao = 0.8f;
        inline float velocidadeAgressiva = 1.f;
        inline float velocidadeToretto = 0.55f;

        /* MACROS */
        inline std::int32_t tempoFreioDeMao = 60;

        std::atomic<bool> marchaAutomatica{true}; // Variável para marcha automática -- variação linear de acordo com a velocidade
        std::atomic<bool> marchaManual{false}; // Variável para marcha manual -- variação de ajuste fixo
        inline std::int32_t limiteTrocaMarcha = 400; // A partir dessa velocidade o robô vai trocar o valor da velocidade angular pela marcha manual (se true)
        inline float primeiraMarchaAngular = 0.9f; // Valor que multiplica a velocidade angular quando o robô está na primeira marcha
        inline float segundaMarchaAngular = 0.8f; // Valor que multiplica a velocidade angular quando o robô está na segunda marcha

        inline std::int32_t tempoGiro45Horario      = 45;
        inline std::int32_t tempoGiro45AntiHorario  = 45;
        inline std::int32_t tempoGiro90Horario      = 80;
        inline std::int32_t tempoGiro90AntiHorario  = 80;
        inline std::int32_t tempoGiro180Horario     = 200;
        inline std::int32_t tempoGiro180AntiHorario = 200;

        inline std::int32_t tempoFrenteZigZagHorario        = 155;
        inline std::int32_t tempoFrenteZigZagAntiHorario    = 155;
        inline std::int32_t tempoOrtogonalZigZagHorario     = 180;
        inline std::int32_t tempoOrtogonalZigZagAntiHorario = 180;
        
        inline std::int32_t velocidadeFrenteZigZagHorario        = 700;
        inline std::int32_t velocidadeFrenteZigZagAntiHorario    = 700;
        inline std::int32_t velocidadeOrtogonalZigZagHorario     = 700;
        inline std::int32_t velocidadeOrtogonalZigZagAntiHorario = 700;

    #elif defined FROES
        constexpr const char* nomeRobo = "Hockey-Froes";

        inline float velocidadePadrao = 0.8f;
        inline float velocidadeAgressiva = 1.f;
        inline float velocidadeToretto = 0.55f;

        /* MACROS */
        inline std::int32_t tempoFreioDeMao = 60;

        std::atomic<bool> marchaAutomatica{true}; // Variável para marcha automática -- variação linear de acordo com a velocidade
        std::atomic<bool> marchaManual{false}; // Variável para marcha manual -- variação de ajuste fixo
        inline std::int32_t limiteTrocaMarcha = 400; // A partir dessa velocidade o robô vai trocar o valor da velocidade angular pela marcha manual (se true)
        inline float primeiraMarchaAngular = 0.9f; // Valor que multiplica a velocidade angular quando o robô está na primeira marcha
        inline float segundaMarchaAngular = 0.8f; // Valor que multiplica a velocidade angular quando o robô está na segunda marcha

        inline std::int32_t tempoGiro45Horario      = 50;
        inline std::int32_t tempoGiro45AntiHorario  = 50;
        inline std::int32_t tempoGiro90Horario      = 100;
        inline std::int32_t tempoGiro90AntiHorario  = 100;
        inline std::int32_t tempoGiro180Horario     = 200;
        inline std::int32_t tempoGiro180AntiHorario = 200;

        inline std::int32_t tempoFrenteZigZagHorario        = 155;
        inline std::int32_t tempoFrenteZigZagAntiHorario    = 155;
        inline std::int32_t tempoOrtogonalZigZagHorario     = 180;
        inline std::int32_t tempoOrtogonalZigZagAntiHorario = 180;
        
        inline std::int32_t velocidadeFrenteZigZagHorario        = 700;
        inline std::int32_t velocidadeFrenteZigZagAntiHorario    = 700;
        inline std::int32_t velocidadeOrtogonalZigZagHorario     = 700;
        inline std::int32_t velocidadeOrtogonalZigZagAntiHorario = 700;

    #elif defined CERQUEIRA
        constexpr const char* nomeRobo = "Hockey-Cerqueira";

        inline float velocidadePadrao = 0.8f;
        inline float velocidadeAgressiva = 1.f;
        inline float velocidadeToretto = 0.55f;

        /* MACROS */
        inline std::int32_t tempoFreioDeMao = 60;

        std::atomic<bool> marchaAutomatica{true}; // Variável para marcha automática -- variação linear de acordo com a velocidade
        std::atomic<bool> marchaManual{false}; // Variável para marcha manual -- variação de ajuste fixo
        inline std::int32_t limiteTrocaMarcha = 400; // A partir dessa velocidade o robô vai trocar o valor da velocidade angular pela marcha manual (se true)
        inline float primeiraMarchaAngular = 0.9f; // Valor que multiplica a velocidade angular quando o robô está na primeira marcha
        inline float segundaMarchaAngular = 0.8f; // Valor que multiplica a velocidade angular quando o robô está na segunda marcha

        inline std::int32_t tempoGiro45Horario      = 50;
        inline std::int32_t tempoGiro45AntiHorario  = 50;
        inline std::int32_t tempoGiro90Horario      = 100;
        inline std::int32_t tempoGiro90AntiHorario  = 100;
        inline std::int32_t tempoGiro180Horario     = 200;
        inline std::int32_t tempoGiro180AntiHorario = 200;

        inline std::int32_t tempoFrenteZigZagHorario        = 155;
        inline std::int32_t tempoFrenteZigZagAntiHorario    = 155;
        inline std::int32_t tempoOrtogonalZigZagHorario     = 180;
        inline std::int32_t tempoOrtogonalZigZagAntiHorario = 180;
        
        inline std::int32_t velocidadeFrenteZigZagHorario        = 700;
        inline std::int32_t velocidadeFrenteZigZagAntiHorario    = 700;
        inline std::int32_t velocidadeOrtogonalZigZagHorario     = 700;
        inline std::int32_t velocidadeOrtogonalZigZagAntiHorario = 700;

    #else // default

        constexpr const char* nomeRobo = "Hockey";

        inline float velocidadePadrao = 0.8f;
        inline float velocidadeAgressiva = 1.f;
        inline float velocidadeToretto = 0.55f;

        /* MACROS */
        inline std::int32_t tempoFreioDeMao = 60;

        std::atomic<bool> marchaAutomatica{true}; // Variável para marcha automática -- variação linear de acordo com a velocidade
        std::atomic<bool> marchaManual{false}; // Variável para marcha manual -- variação de ajuste fixo
        inline std::int32_t limiteTrocaMarcha = 400; // A partir dessa velocidade o robô vai trocar o valor da velocidade angular pela marcha manual (se true)
        inline float primeiraMarchaAngular = 0.9f; // Valor que multiplica a velocidade angular quando o robô está na primeira marcha
        inline float segundaMarchaAngular = 0.8f; // Valor que multiplica a velocidade angular quando o robô está na segunda marcha

        inline std::int32_t tempoGiro45Horario      = 50;
        inline std::int32_t tempoGiro45AntiHorario  = 50;
        inline std::int32_t tempoGiro90Horario      = 100;
        inline std::int32_t tempoGiro90AntiHorario  = 100;
        inline std::int32_t tempoGiro180Horario     = 200;
        inline std::int32_t tempoGiro180AntiHorario = 200;

        inline std::int32_t tempoFrenteZigZagHorario        = 155;
        inline std::int32_t tempoFrenteZigZagAntiHorario    = 155;
        inline std::int32_t tempoOrtogonalZigZagHorario     = 180;
        inline std::int32_t tempoOrtogonalZigZagAntiHorario = 180;
        
        inline std::int32_t velocidadeFrenteZigZagHorario        = 700;
        inline std::int32_t velocidadeFrenteZigZagAntiHorario    = 700;
        inline std::int32_t velocidadeOrtogonalZigZagHorario     = 700;
        inline std::int32_t velocidadeOrtogonalZigZagAntiHorario = 700;
        
    #endif // Condicional ANA || FROES || CERQUEIRA || default

    float percentualVelocidade = velocidadePadrao;
}
#endif // HOCKEY
