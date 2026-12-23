/**
 * @file externos.hpp
 * 
 * @brief Arquivo com includes de bibliotecas externas utilizadas no projeto
 * 
 * @note A importância desse arquivo é para evitar que o compilador gere warnings de bibliotecas externas, marcando elas como "system header"
 */

#pragma once
#pragma GCC system_header

#include <uni.h>
#include <btstack.h>
#include <btstack_port_esp32.h>
#include <btstack_run_loop.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "driver/mcpwm_timer.h"
#include "driver/mcpwm_oper.h"
#include "driver/mcpwm_cmpr.h"
#include "driver/mcpwm_gen.h"
#include "hal/gpio_types.h"
#include "hal/gpio_ll.h"

#include "esp_err.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "nvs_flash.h"