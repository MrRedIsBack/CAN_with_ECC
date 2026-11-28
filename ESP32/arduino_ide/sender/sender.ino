#include "driver/twai.h"

#define TX_GPIO GPIO_NUM_5
#define RX_GPIO GPIO_NUM_4

void setup() {
  Serial.begin(115200);
  delay(500);

  twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(TX_GPIO, RX_GPIO, TWAI_MODE_NORMAL);
  twai_timing_config_t  t = TWAI_TIMING_CONFIG_500KBITS();
  twai_filter_config_t  f = TWAI_FILTER_CONFIG_ACCEPT_ALL();

  if (twai_driver_install(&g, &t, &f) != ESP_OK) {
    Serial.println("driver install failed");
    while (1) delay(1000);
  }
  if (twai_start() != ESP_OK) {
    Serial.println("start failed");
    while (1) delay(1000);
  }
  Serial.println("TWAI up at 500 kbit/s");
}

void loop() {
  twai_message_t msg = {};
  msg.identifier       = 0x123;
  msg.extd             = 0;   // 11-bit standard ID
  msg.data_length_code = 8;
  for (int i = 0; i < 8; i++) msg.data[i] = i;

  esp_err_t r = twai_transmit(&msg, pdMS_TO_TICKS(1000));
  Serial.println(r == ESP_OK ? "sent" : "tx failed");
  delay(1000);
}