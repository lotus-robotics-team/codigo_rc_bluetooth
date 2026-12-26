/**
 * @file servidor.hpp
 * @brief Servidor WebSocket em ws://192.168.4.1/ws, que apenas transporta texto entre o robô e o aplicativo
 */

#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <unistd.h>

#include "esp_err.h"
#include "esp_http_server.h"

class Servidor {
    public:
        using AoReceber = void (*)(std::string_view texto) noexcept;

    private:
        static constexpr std::size_t TAMANHO_MAXIMO = 128; // maior mensagem aceita do aplicativo
        static constexpr int SEM_CLIENTE = -1;

        inline static httpd_handle_t servidor = nullptr;
        inline static AoReceber aoReceber = nullptr;
        inline static std::atomic<int> cliente{SEM_CLIENTE};
        inline static std::atomic<bool> novaConexao{false};

        static esp_err_t receber(httpd_req_t* requisicao) noexcept {
            if (requisicao->method == HTTP_GET) { // o aplicativo acabou de conectar
                cliente.store(httpd_req_to_sockfd(requisicao));
                novaConexao.store(true);

                return ESP_OK;
            }

            std::array<std::uint8_t, TAMANHO_MAXIMO> dados;
            httpd_ws_frame_t quadro = {};
            quadro.payload = dados.data();

            const esp_err_t erro = httpd_ws_recv_frame(requisicao, &quadro, dados.size());
            if (erro != ESP_OK) return erro; // mensagem grande demais ou inválida: o servidor fecha a conexão

            if (quadro.type == HTTPD_WS_TYPE_TEXT) {
                aoReceber({reinterpret_cast<const char*>(dados.data()), quadro.len});
            }

            return ESP_OK;
        }

        static void aoFechar(httpd_handle_t /*servidor*/, int conexao) noexcept {
            int esperado = conexao;
            cliente.compare_exchange_strong(esperado, SEM_CLIENTE); // só esquece se for o cliente atual

            close(conexao);
        }

    public:
        Servidor() = delete; // sem objetos

        /**
         * @brief Função para iniciar o servidor
         * @param funcao Função chamada a cada mensagem recebida, na task do servidor
         */
        [[nodiscard]] static esp_err_t iniciar(AoReceber funcao) noexcept {
            aoReceber = funcao;

            httpd_config_t config = HTTPD_DEFAULT_CONFIG();
            config.core_id = 0;             // núcleo do bluetooth de SO
            config.task_priority = 3;       // abaixo da task do bluetooth (5)
            config.stack_size = 6144;
            config.max_open_sockets = 2;
            config.lru_purge_enable = true; // uma conexão nova derruba a mais antiga que ficou presa
            config.send_wait_timeout = 2;
            config.close_fn = aoFechar;

            const esp_err_t erro = httpd_start(&servidor, &config);
            if (erro != ESP_OK) return erro;

            httpd_uri_t rota = {};
            rota.uri = "/ws";
            rota.method = HTTP_GET;
            rota.handler = receber;
            rota.is_websocket = true;

            return httpd_register_uri_handler(servidor, &rota);
        }

        [[nodiscard]] static bool conectado() noexcept {
            return cliente.load() != SEM_CLIENTE;
        }

        /// @return true uma única vez a cada aplicativo que conecta
        [[nodiscard]] static bool conectouAgora() noexcept {
            return novaConexao.exchange(false);
        }

        /**
         * @brief Função para enviar um texto ao aplicativo
         * @attention Espera o envio terminar, por isso só pode ser chamada pela task_config, nunca pelo loop principal
         */
        static void enviar(std::string_view texto) noexcept {
            const int conexao = cliente.load();
            if (conexao == SEM_CLIENTE || texto.empty()) return;

            httpd_ws_frame_t quadro = {};
            quadro.type = HTTPD_WS_TYPE_TEXT;
            quadro.payload = reinterpret_cast<std::uint8_t*>(const_cast<char*>(texto.data())); // o ESP-IDF só lê
            quadro.len = texto.size();

            if (httpd_ws_send_data(servidor, conexao, &quadro) != ESP_OK) {
                httpd_sess_trigger_close(servidor, conexao);
            }
        }
};
