
#include "esp_camera.h"
#include <WiFi.h>
#include "esp_http_server.h"

// WiFi hotspot details
const char* ssid = "DUCT_CAM";
const char* password = "12345678";

// AI Thinker ESP32-CAM pin configuration
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27

#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// Main webpage
static esp_err_t index_handler(httpd_req_t *req) {
  const char* html =
    "<html><head><title>AC Duct Robot Camera</title></head>"
    "<body style='background:#111;color:white;text-align:center;'>"
    "<h2>AC Duct Cleaning Robot</h2>"
    "<h3>Live Camera Monitoring</h3>"
    "<img src='/stream' width='90%'>"
    "</body></html>";

  httpd_resp_set_type(req, "text/html");
  return httpd_resp_send(req, html, HTTPD_RESP_USE_STRLEN);
}

// Camera streaming
static esp_err_t stream_handler(httpd_req_t *req) {

  camera_fb_t *fb = NULL;
  char part_buf[64];

  httpd_resp_set_type(
    req, "multipart/x-mixed-replace;boundary=frame"
  );

  while (true) {

    fb = esp_camera_fb_get();

    if (!fb) {
      break;
    }

    httpd_resp_send_chunk(
      req, "\r\n--frame\r\n", 11
    );

    size_t hlen = snprintf(
      part_buf, sizeof(part_buf),
      "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",
      (unsigned int)fb->len
    );

    esp_err_t res = httpd_resp_send_chunk(
      req, part_buf, hlen
    );

    if (res == ESP_OK) {
      res = httpd_resp_send_chunk(
        req, (const char*)fb->buf, fb->len
      );
    }

    esp_camera_fb_return(fb);
    fb = NULL;

    if (res != ESP_OK) {
      break;
    }
  }

  return ESP_OK;
}

// Start camera webpage server
void startCameraServer() {

  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  httpd_handle_t server = NULL;

  if (httpd_start(&server, &config) == ESP_OK) {

    httpd_uri_t index_uri = {
      .uri = "/",
      .method = HTTP_GET,
      .handler = index_handler,
      .user_ctx = NULL
    };

    httpd_uri_t stream_uri = {
      .uri = "/stream",
      .method = HTTP_GET,
      .handler = stream_handler,
      .user_ctx = NULL
    };

    httpd_register_uri_handler(server, &index_uri);
    httpd_register_uri_handler(server, &stream_uri);
  }
}

void setup() {

  Serial.begin(115200);

  // Camera configuration
  camera_config_t config = {};

  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;

  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;

  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;

  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_VGA;
  config.jpeg_quality = 12;
  config.fb_count = 2;

  // Initialize camera
  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Camera initialization failed!");
    return;
  }

  // Create WiFi hotspot
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println("WiFi hotspot started!");
  Serial.print("Connect to: ");
  Serial.println(ssid);

  Serial.print("Camera webpage: http://");
  Serial.println(WiFi.softAPIP());

  // Start webpage server
  startCameraServer();
}

void loop() {
  delay(1000);
}
