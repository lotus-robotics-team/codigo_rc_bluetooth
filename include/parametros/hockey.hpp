#ifdef HOCKEY

#pragma once

namespace Parametros {
    #ifdef ANA
        constexpr float velocidadePadrao = 0.8f;
        constexpr float velocidadeAgressiva = 1.f;
        constexpr float velocidadeToretto = 0.55f;

        /* MACROS */
        constexpr std::uint64_t tempoFreioDeMao = 60;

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