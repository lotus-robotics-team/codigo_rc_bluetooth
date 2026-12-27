idf_component_register(
    SRCS "main.cpp"
    INCLUDE_DIRS "."
    REQUIRES bluepad32 btstack esp_event esp_http_server esp_netif esp_wifi json nvs_flash
)