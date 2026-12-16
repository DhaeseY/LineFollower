// Proof of concept draadloze communicatie: duplex tekst tussen smartphone en ESP32-S3 via Bluetooth LE.
//   smartphone -> ESP32: de tekst verschijnt in de seriele monitor en de ESP32 antwoordt "ontvangen: ..."
//   ESP32 -> smartphone: tekst uit de seriele monitor verschijnt in de app
// De ESP32-S3 heeft enkel Bluetooth LE. Daarom wordt de Nordic UART Service (NUS) gebruikt,
// die BLE-terminal-apps herkennen als seriele verbinding.
#include <Arduino.h>
#include <BLE2902.h>
#include <BLEDevice.h>
#include <freertos/stream_buffer.h>

constexpr const char* NAAM = "LineFollower";
constexpr const char* NUS_SERVICE = "6E400001-B5A3-F393-E0A9-E50E24DCCA9E";
constexpr const char* NUS_RX = "6E400002-B5A3-F393-E0A9-E50E24DCCA9E";   // smartphone -> ESP32
constexpr const char* NUS_TX = "6E400003-B5A3-F393-E0A9-E50E24DCCA9E";   // ESP32 -> smartphone
constexpr size_t BLE_PAKKET = 20;   // past altijd in een BLE-pakket

BLECharacteristic* zender = nullptr;
StreamBufferHandle_t ontvangen = nullptr;   // BLE draait in een andere taak: bytes veilig doorgeven
volatile bool verbonden = false;

class Verbinding : public BLEServerCallbacks {
  void onConnect(BLEServer*) override { verbonden = true; }
  void onDisconnect(BLEServer* server) override {
    verbonden = false;
    server->startAdvertising();   // opnieuw zichtbaar worden
  }
};

class Ontvanger : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* c) override {
    std::string data = c->getValue();
    xStreamBufferSend(ontvangen, data.data(), data.size(), 0);
  }
};

void stuurNaarSmartphone(const String& tekst) {
  if (!verbonden) return;
  for (size_t i = 0; i < tekst.length(); i += BLE_PAKKET) {
    size_t n = min(BLE_PAKKET, (size_t)tekst.length() - i);
    zender->setValue((uint8_t*)tekst.c_str() + i, n);
    zender->notify();
    delay(10);   // de BLE-stack tijd geven om te versturen
  }
}

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(50);
  ontvangen = xStreamBufferCreate(512, 1);

  BLEDevice::init(NAAM);
  BLEServer* server = BLEDevice::createServer();
  server->setCallbacks(new Verbinding());
  BLEService* service = server->createService(NUS_SERVICE);
  zender = service->createCharacteristic(NUS_TX, BLECharacteristic::PROPERTY_NOTIFY);
  zender->addDescriptor(new BLE2902());
  BLECharacteristic* rx = service->createCharacteristic(
      NUS_RX, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  rx->setCallbacks(new Ontvanger());
  service->start();

  BLEDevice::getAdvertising()->addServiceUUID(NUS_SERVICE);
  BLEDevice::getAdvertising()->setScanResponse(true);
  BLEDevice::startAdvertising();
  Serial.printf("Bluetooth LE actief als '%s'\n", NAAM);
}

void loop() {
  static bool vorigeStatus = false;
  if (verbonden != vorigeStatus) {
    vorigeStatus = verbonden;
    Serial.println(vorigeStatus ? "smartphone verbonden" : "verbinding verbroken");
  }

  // smartphone -> ESP32
  char buffer[129];
  size_t n = xStreamBufferReceive(ontvangen, buffer, sizeof(buffer) - 1, 0);
  if (n > 0) {
    buffer[n] = '\0';
    String tekst(buffer);
    tekst.trim();
    Serial.printf("van smartphone: %s\n", tekst.c_str());
    stuurNaarSmartphone("ontvangen: " + tekst + "\n");
  }

  // ESP32 (seriele monitor) -> smartphone
  if (Serial.available()) {
    String tekst = Serial.readStringUntil('\n');
    tekst.trim();
    if (!tekst.isEmpty()) stuurNaarSmartphone(tekst + "\n");
  }
}
