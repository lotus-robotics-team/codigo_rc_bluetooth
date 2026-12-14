#ifdef CHIHIRO

#pragma once

#include <cstdint>

#include "eletronica/config.hpp"
namespace Parametros {
    constexpr float velocidadePadrao = 0.4f;
    constexpr float velocidadeAgressiva = 0.45f;
    constexpr float velocidadeToretto = 0.55f;

    float percentualVelocidade = velocidadePadrao;

    /* MACROS */
    constexpr std::uint64_t tempoFreioDeMao = 60;

    constexpr std::uint64_t tempoGiro45Horario      = 40;
    constexpr std::uint64_t tempoGiro45AntiHorario  = 40;
    constexpr std::uint64_t tempoGiro90Horario      = 70;
    constexpr std::uint64_t tempoGiro90AntiHorario  = 70;
    constexpr std::uint64_t tempoGiro180Horario     = 200;
    constexpr std::uint64_t tempoGiro180AntiHorario = 200;

    constexpr std::uint64_t tempoFrenteZigZagHorario     = 155;
    constexpr std::uint64_t tempoFrenteZigZagAntiHorario = 155;
    constexpr std::uint64_t tempoOrtogonalZigZagHorario  = 180;
    constexpr std::uint64_t tempoOrtogonalZigZagAntiHorario = 180;
}
#endif