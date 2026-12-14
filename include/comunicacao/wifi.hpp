#pragma once

#include <cstdint>
#include <string_view>
#include <cstring>
#include <algorithm>
#include <atomic>

#include "esp_err.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs_flash.h"

class WiFi {
    private:
        // Configurações do Wi-Fi
        constexpr std::string_view SENHA = "billieeilish";
        constexpr std:uint8_t CANAL = 6;
        constexpr std::uint8_t MAX_APARELHOS = 1;
}