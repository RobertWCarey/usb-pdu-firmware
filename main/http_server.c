/*
 * Copyright 2022 Robert Carey
 */



#include "esp_event.h"
#include "esp_log.h"
#include "esp_http_server.h"
#include "esp_chip_info.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "cJSON.h"
#include "channel.h"

static const char *TAG = "http_server";

/* Simple handler for getting system handler */
static esp_err_t system_info_get_handler(httpd_req_t *req)
{
    httpd_resp_set_type(req, "application/json");
    cJSON *root = cJSON_CreateObject();
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);
    cJSON_AddStringToObject(root, "version", IDF_VER);
    cJSON_AddNumberToObject(root, "cores", chip_info.cores);
    const char *sys_info = cJSON_Print(root);
    httpd_resp_sendstr(req, sys_info);
    free((void *)sys_info);
    cJSON_Delete(root);
    return ESP_OK;
}

/* Simple handler for channel control */
static esp_err_t channel_post_handler(httpd_req_t *req)
{
    int total_len = req->content_len;
    int cur_len = 0;
    char buf[100];
    int received = 0;

    if (total_len >= sizeof(buf)) {
        /* Respond with 500 Internal Server Error */
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "content too long");
        return ESP_FAIL;
    }
    while (cur_len < total_len) {
        received = httpd_req_recv(req, buf + cur_len, total_len);
        if (received <= 0) {
            /* Respond with 500 Internal Server Error */
            httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR,
                                "Failed to post control value");
            return ESP_FAIL;
        }
        cur_len += received;
    }
    buf[total_len] = '\0';

    cJSON *root = cJSON_Parse(buf);
    if (!root)
    {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST,
                            "Invalid values received");
        return ESP_OK;
    }

    ESP_LOGI(TAG, "DATA: %s", cJSON_Print(root));

    cJSON *channel_idx = cJSON_GetObjectItem(root, "channel");
    cJSON *channel_state = cJSON_GetObjectItem(root, "state");

    if (!cJSON_IsNumber(channel_idx) || !cJSON_IsNumber(channel_state))
    {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST,
                            "Invalid values received");
        cJSON_Delete(root);
        return ESP_OK;
    }

    ESP_LOGI(TAG, "Channel %d, state %d", channel_idx->valueint, channel_state->valueint);

    enum channels channel;
    bool channel_valid = true;
    switch (channel_idx->valueint)
    {
    case 1: channel = CH_1; break;
    case 2: channel = CH_2; break;
    case 3: channel = CH_3; break;
    case 4: channel = CH_4; break;
    default: channel_valid = false; break;
    }

    if (!channel_valid)
    {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST,
                            "Invalid channel number");
        cJSON_Delete(root);
        return ESP_OK;
    }

    if (channel_state->valueint)
    {
        channel_turn_on(channel);
    }
    else
    {
        channel_turn_off(channel);
    }

    cJSON_Delete(root);
    httpd_resp_sendstr(req, "Post control value successfully");
    return ESP_OK;
}

static esp_err_t start_rest_server(httpd_handle_t *server)
{
    /* URI handler for fetching system info */
    httpd_uri_t system_info_get_uri = {
        .uri = "/info",
        .method = HTTP_GET,
        .handler = system_info_get_handler,
        .user_ctx = NULL
    };
    httpd_register_uri_handler(*server, &system_info_get_uri);

    /* URI handler for light brightness control */
    httpd_uri_t channel_post_uri = {
        .uri = "/channel",
        .method = HTTP_POST,
        .handler = channel_post_handler,
        .user_ctx = NULL
    };
    httpd_register_uri_handler(*server, &channel_post_uri);

    return ESP_OK;
}


static httpd_handle_t start_webserver(void)
{
    httpd_handle_t server = NULL;
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.lru_purge_enable = true;

    // Start the httpd server
    ESP_LOGI(TAG, "Starting server on port: '%d'", config.server_port);
    if (httpd_start(&server, &config) == ESP_OK) {
        // Set URI handlers
        ESP_LOGI(TAG, "Registering URI handlers");
        start_rest_server(&server);
        return server;
    }

    ESP_LOGI(TAG, "Error starting server!");
    return NULL;
}

static void stop_webserver(httpd_handle_t server)
{
    // Stop the httpd server
    httpd_stop(server);
}

static void disconnect_handler(void* arg, esp_event_base_t event_base,
                               int32_t event_id, void* event_data)
{
    httpd_handle_t* server = (httpd_handle_t*) arg;
    if (*server) {
        ESP_LOGI(TAG, "Stopping webserver");
        stop_webserver(*server);
        *server = NULL;
    }
}

static void connect_handler(void* arg, esp_event_base_t event_base,
                            int32_t event_id, void* event_data)
{
    httpd_handle_t* server = (httpd_handle_t*) arg;
    if (*server == NULL) {
        ESP_LOGI(TAG, "Starting webserver");
        *server = start_webserver();
    }
}


void http_server_init(void)
{
    static httpd_handle_t server = NULL;

    /* Register event handlers to stop the server when Wi-Fi is disconnected,
     * and re-start it upon connection.
     */
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP,
                                               &connect_handler, &server));
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, WIFI_EVENT_STA_DISCONNECTED,
                                               &disconnect_handler, &server));
}
