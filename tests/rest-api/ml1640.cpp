#include <cassert>
#include <cstdio>
#include <string>

constexpr int WIFI_STA = 1, ESP_OK = 0, ESP_FAIL = -1;
#define ESP_ERROR_CHECK(result) assert((result) == ESP_OK)
struct {
  bool radio = false;
  void persistent(bool enabled) { assert(!enabled); }
  void setHostname(std::string name) { assert(!radio && name == "ML-1640"); }
  bool mode(int mode) { return radio = (mode == WIFI_STA); }
} WiFi;
struct {
  std::string password;
  void printf(const char *, const char *value) { password = value; }
} Serial;
unsigned esp_random() {
  assert(WiFi.radio);
  static unsigned next;
  return ++next;
}

#include "main.cpp"

std::string setupPassword;
bool httpOffered, selected, polled;
void PrinterNetwork::begin(const char *, const char *ssid, const char *password, const char *) {
  assert(std::string(ssid) == "OpenGate-ML1640");
  setupPassword = password;
  assert(setupPassword.size() >= 8 && setupPassword.size() <= 63);
}
void PrinterNetwork::offerHttpPrint() { httpOffered = true; }
void PrinterNetwork::poll() { polled = true; }
void RawUsbPrinter::begin(uint16_t vendor, uint16_t product) {
  selected = vendor == 0x04e8 && product == 0x3292;
}

int main() {
  setup();
  loop();
  assert(selected && httpOffered && polled && Serial.password == setupPassword);
  auto previous = setupPassword;
  WiFi.radio = false;
  setup();
  assert(setupPassword != previous && Serial.password == setupPassword);
}
