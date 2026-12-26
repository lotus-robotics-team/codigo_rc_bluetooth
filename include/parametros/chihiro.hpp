#ifdef CHIHIRO

#pragma once

#include <cstdint>
#include <atomic>

#include "eletronica/config.hpp"
namespace Parametros {
    constexpr const char* nomeRobo = "Chihiro";

    inline float velocidadePadrao = 0.4f;
    inline float velocidadeAgressiva = 0.45f;
    inline float velocidadeToretto = 0.55f;

    float percentualVelocidade = velocidadePadrao;

    std::atomic<bool> marchaAutomatica{true};    // Variável para marcha automática -- variação linear de acordo com a velocidade
    std::atomic<bool> marchaManual{false};       // Variável para marcha manual -- variação de ajuste fixo
    inline std::int32_t limiteTrocaMarcha = 400; // A partir dessa velocidade o robô vai trocar o valor da velocidade angular pela marcha manual (se true)
    inline float primeiraMarchaAngular = 0.9f;   // Valor que multiplica a velocidade angular quando o robô está na primeira marcha
    inline float segundaMarchaAngular = 0.8f;    // Valor que multiplica a velocidade angular quando o robô está na segunda marcha

    /* MACROS */
    inline std::int32_t tempoFreioDeMao = 60;

    inline std::int32_t tempoGiro45Horario      = 40;
    inline std::int32_t tempoGiro45AntiHorario  = 40;
    inline std::int32_t tempoGiro90Horario      = 70;
    inline std::int32_t tempoGiro90AntiHorario  = 70;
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
}
#endif
