// Arquivo de pinagem das placas

#pragma once

#include "driver/gpio.h"
#include "driver/ledc.h"

namespace Pino {
    #if defined (CHIHIRO)

        inline constexpr int MOTOR_DIREITO_IN1  = 23;
        inline constexpr int MOTOR_DIREITO_IN2  = 22;
        inline constexpr int MOTOR_ESQUERDO_IN1 = 19;
        inline constexpr int MOTOR_ESQUERDO_IN2 = 18;

        inline constexpr int SERVO = 25;

        inline constexpr gpio_num_t LED = GPIO_NUM_26;

    #elif defined (HOCKEY)
    
        inline constexpr int MOTOR_ESQUERDO_D0 = 4;
        inline constexpr int MOTOR_ESQUERDO_D1 = 18;
        inline constexpr int MOTOR_DIREITO_D2  = 16;
        inline constexpr int MOTOR_DIREITO_D3  = 17;

        inline constexpr gpio_num_t LED = GPIO_NUM_23;

    #endif
}

#if defined (CHIHIRO)
    namespace Canal {
        constexpr ledc_channel_t SERVO = LEDC_CHANNEL_0;
    }
#endif