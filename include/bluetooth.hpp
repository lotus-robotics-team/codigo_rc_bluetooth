
/**
 * @file bluetooth.hpp
 * @brief Conexão com o controle
 * @attention Somente a task do bluetooth pode enviar coisas ao controle!
 */

#pragma once

#include "controle.hpp"
#include "eletronica/config.hpp"

#include <atomic>
#include <cstdint>

#include <uni.h>
#include <btstack.h>
#include <btstack_port_esp32.h>
#include <btstack_run_loop.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "esp_log.h"

class Bluetooth {
    private:
        static void callbackOnInit(int argc, const char** argv) noexcept {}

        static void callbackOnInitComplete(void) noexcept {
            uni_bt_start_scanning_and_autoconnect_unsafe();
            uni_bt_allow_incoming_connections(true);
        }

        static void callbackOnDeviceConnected(uni_hid_device_t* device) noexcept {}

        static void callbackOnDeviceDisconnected(uni_hid_device_t* device) noexcept {
            if (!Controle::desconectar(device)) return; // Se o controle desconectado não for o ativo, não faz nada

            motorEsquerdo.freiar();
            motorDireito.freiar();
            led.desligar();
        }

        static uni_error_t callbackOnDeviceReady(uni_hid_device_t* device) noexcept {
            if (device == nullptr) return UNI_ERROR_INVALID_DEVICE;

            if (!Controle::conectar(device)) return UNI_ERROR_NO_SLOTS; // Se já houver um controle ativo, não conecta outro

            uni_bt_stop_scanning_unsafe(); // Desabilita novas conexões

            led.ligar(); // Liga o LED da placa

            return UNI_ERROR_SUCCESS;
        }

        static void callbackOnGamepadData(uni_hid_device_t* device, uni_controller_t* controller) noexcept {
            Controle::receberPacote(device, controller);
        }

        static void callbackOnOobEvent(uni_platform_oob_event_t event, void* data) noexcept {}

        inline static constinit uni_platform platform = {
            .name = "RoboRC",
            .init = callbackOnInit,
            .on_init_complete = callbackOnInitComplete,
            .on_device_discovered = nullptr,
            .on_device_connected = callbackOnDeviceConnected,
            .on_device_disconnected = callbackOnDeviceDisconnected,
            .on_device_ready = callbackOnDeviceReady,
            .on_gamepad_data = nullptr,
            .on_controller_data = callbackOnGamepadData,
            .get_property = nullptr,
            .on_oob_event = callbackOnOobEvent,
            .device_dump = nullptr,
            .register_console_cmds = nullptr
        };

        static void taskBluetooth(void* pvParameters) noexcept {
            btstack_init(); // Inicia a stack do bluetooth

            uni_platform_set_custom(&platform); // Ativa a plataforma customizada montada

            uni_init(0, nullptr); // Inicia a máquina de estados do bluepad32

            btstack_run_loop_execute(); // Loop infinito do bluetooth

            vTaskDelete(nullptr); // Segurança (O ideal é que isso nunca chegue a acontecer)
        }

    public:
        Bluetooth() = delete; // sem objetos

        /// @brief Método para iniciar a task do bluetooth
        static void init() noexcept {
            const BaseType_t taskCriada = xTaskCreatePinnedToCore(
                taskBluetooth,
                "task_bluetooth",
                8192,        // pilha de 8KB
                nullptr,
                5,           // prioridade 5
                nullptr,
                0            // Bluetooth rodando no núcleo 0
            );

            ESP_ERROR_CHECK(taskCriada == pdPASS ? ESP_OK : ESP_ERR_NO_MEM);
        }
};