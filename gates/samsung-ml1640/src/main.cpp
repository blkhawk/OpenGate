#include <Arduino.h>
#include <WiFi.h>
#include <PrinterNetwork.h>
#include <RawUsbPrinter.h>

void setup() {
  WiFi.persistent(false);
  WiFi.setHostname("ML-1640");

  // Start the radio before drawing a fresh setup password for this boot.
  ESP_ERROR_CHECK(WiFi.mode(WIFI_STA) ? ESP_OK : ESP_FAIL);
  char password[17];
  snprintf(password, sizeof(password), "%08x%08x", unsigned(esp_random()), unsigned(esp_random()));
  PrinterNetwork::begin("Samsung ML-1640", "OpenGate-ML1640", password);
  Serial.printf("Setup Wi-Fi password: %s\n", password);
  PrinterNetwork::offerHttpPrint();

  // The host driver renders SPL2. Only forward jobs to the ML-1640.
  RawUsbPrinter::begin(0x04e8, 0x3292);
}

void loop() {
  PrinterNetwork::poll();
}
