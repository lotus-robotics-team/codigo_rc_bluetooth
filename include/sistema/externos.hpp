/**
 * @file externos.hpp
 * 
 * @brief Arquivo com includes de bibliotecas externas utilizadas no projeto
 * 
 * @note A importância desse arquivo é para evitar que o compilador gere warnings de bibliotecas externas, marcando elas como "system header"
 */

#pragma once
#pragma GCC system_header

// bluepad32 & btstack
#include <uni.h>
#include <btstack.h>
#include <btstack_port_esp32.h>
#include <btstack_run_loop.h>

// FreeRTOS
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"

// Periféricos do ESP32
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "driver/mcpwm_timer.h"
#include "driver/mcpwm_oper.h"
#include "driver/mcpwm_cmpr.h"
#include "driver/mcpwm_gen.h"
#include "hal/gpio_types.h"
#include "hal/gpio_ll.h"

// Sistema do ESP32
#include "esp_err.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "nvs.h"
#include "nvs_flash.h"

// Comunicação Wi-Fi
#include "esp_check.h"
#include "esp_event.h"
#include "esp_http_server.h"
#include "esp_netif.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include <cJSON.h>