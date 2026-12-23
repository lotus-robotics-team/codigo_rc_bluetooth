// Classe para controle do LED

#pragma once

#include <cstdint>

#include "driver/gpio.h"
#include "esp_err.h"
#include "hal/gpio_ll.h"

/**
 * @brief Classe para controle de um LED conectado a um pino GPIO específico controlado direto pelo hardware
 * @tparam PinoLed O pino GPIO ao qual o LED está conectado
 */
template <gpio_num_t PinoLed>
class LED {
    static_assert(GPIO_IS_VALID_OUTPUT_GPIO(PinoLed), "GPIO inválido para saída");

    private:
        static constexpr std::uint32_t MASCARA = std::uint32_t{1} << (PinoLed % 32);

    public:
        LED() = default;

        // Proteção contra cópias
        LED(const LED&) = delete;
        LED& operator=(const LED&) = delete;

        /// @brief Inicializa o pino do LED
        static void begin() noexcept{
            desligar(); // garante que será iniciado desligado

            gpio_config_t config = {
                .pin_bit_mask = (1ULL << PinoLed),
                .mode = GPIO_MODE_OUTPUT,
                .pull_up_en = GPIO_PULLUP_DISABLE,
                .pull_down_en = GPIO_PULLDOWN_DISABLE,
                .intr_type = GPIO_INTR_DISABLE
            };

            ESP_ERROR_CHECK(gpio_config(&config));
        }

        /// @brief Liga o LED
        static void ligar() noexcept {
            gpio_ll_set_level(&GPIO, PinoLed, 1);
        }

        /// @brief Desliga o LED
        static void desligar() noexcept {
            gpio_ll_set_level(&GPIO, PinoLed, 0);
        }

        /// @brief Alterna o estado do LED (ligado/desligado)
        static void alternar() noexcept {
            getEstado() ? desligar() : ligar();
        }

        /**
         * @brief Método para obter o estado atual do LED
         * @return true se o LED estiver ligado, false caso contrário
         */
        [[nodiscard]] static bool getEstado() noexcept {
            if constexpr (PinoLed < 32) {
                return (GPIO.out & MASCARA) != 0;
            }

            else {
                return (GPIO.out1.val & MASCARA) != 0;
            }
        }
};