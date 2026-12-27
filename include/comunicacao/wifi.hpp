/**
 * @file wifi.hpp
 * @brief Rede Wi-Fi criada pelo robô (SoftAP) para o aplicativo se conectar
 */

#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <string_view>

#include "comunicacao/tabela_parametros.hpp"

#include "esp_check.h"
#include "esp_err.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"

class WiFi {
    private:
        static constexpr const char* TAG = "wifi_robo";
        static constexpr std::string_view SENHA = "billieeilish";

        static constexpr std::uint8_t CANAL = 6;
        static constexpr std::uint8_t MAX_APARELHOS = 1;
        static constexpr std::uint16_t TEMPO_INATIVO = 30; // segundos até liberar a vaga de um aparelho

    public:
        WiFi() = delete; // sem objetos

        /**
         * @brief Função para criar a rede do robô, no endereço 192.168.4.1
         * @return ESP_OK se a rede está no ar
         */
        [[nodiscard]] static esp_err_t iniciar() noexcept {
            ESP_RETURN_ON_ERROR(esp_netif_init(), TAG, "netif");
            ESP_RETURN_ON_ERROR(esp_event_loop_create_default(), TAG, "eventos");
            ESP_RETURN_ON_FALSE(esp_netif_create_default_wifi_ap() != nullptr, ESP_ERR_NO_MEM, TAG, "interface");

            const wifi_init_config_t configInicial = WIFI_INIT_CONFIG_DEFAULT();
            ESP_RETURN_ON_ERROR(esp_wifi_init(&configInicial), TAG, "init");
            ESP_RETURN_ON_ERROR(esp_wifi_set_storage(WIFI_STORAGE_RAM), TAG, "storage"); // não grava a rede na flash

            wifi_config_t config = {};
            char* const nome = reinterpret_cast<char*>(config.ap.ssid);
            std::snprintf(nome, sizeof(config.ap.ssid), "%s", Parametros::nomeRobo);
            std::ranges::copy(SENHA, config.ap.password);
            config.ap.channel = CANAL;
            config.ap.max_connection = MAX_APARELHOS;
            config.ap.authmode = WIFI_AUTH_WPA2_PSK;

            ESP_RETURN_ON_ERROR(esp_wifi_set_mode(WIFI_MODE_AP), TAG, "modo");
            ESP_RETURN_ON_ERROR(esp_wifi_set_config(WIFI_IF_AP, &config), TAG, "config");
            ESP_RETURN_ON_ERROR(esp_wifi_start(), TAG, "start");
            ESP_RETURN_ON_ERROR(esp_wifi_set_inactive_time(WIFI_IF_AP, TEMPO_INATIVO), TAG, "inatividade");

            return ESP_OK;
        }
};
