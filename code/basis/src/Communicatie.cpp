#include "Communicatie.h"

#include <BLE2902.h>
#include <BLEDevice.h>

namespace {
constexpr const char* NUS_SERVICE = "6E400001-B5A3-F393-E0A9-E50E24DCCA9E";
constexpr const char* NUS_RX = "6E400002-B5A3-F393-E0A9-E50E24DCCA9E";   // smartphone -> robot
constexpr const char* NUS_TX = "6E400003-B5A3-F393-E0A9-E50E24DCCA9E";   // robot -> smartphone
constexpr size_t BLE_PAKKET = 20;        // past altijd in een BLE-pakket
constexpr uint32_t PAKKET_MS = 10;       // tijd tussen twee pakketten
constexpr size_t MAX_WACHTRIJ = 3000;    // wat er niet meer bij kan, valt weg

BLECharacteristic* zender = nullptr;
volatile bool verbonden = false;

class Verbinding : public BLEServerCallbacks {
  void onConnect(BLEServer*) override { verbonden = true; }
  void onDisconnect(BLEServer* server) override {
    verbonden = false;
    server->startAdvertising();
  }
};

// Draait in de BLE-taak: geeft de bytes veilig door aan loop()
class Ontvanger : public BLECharacteristicCallbacks {
 public:
  explicit Ontvanger(StreamBufferHandle_t doel) : doel(doel) {}
  void onWrite(BLECharacteristic* c) override {
    std::string data = c->getValue();
    xStreamBufferSend(doel, data.data(), data.size(), 0);
  }

 private:
  StreamBufferHandle_t doel;
};
}  // namespace

BleStream ble;
Uitvoer uit;

void BleStream::begin(const char* naam) {
  ontvangen = xStreamBufferCreate(512, 1);
  BLEDevice::init(naam);
  BLEServer* server = BLEDevice::createServer();
  server->setCallbacks(new Verbinding());
  BLEService* service = server->createService(NUS_SERVICE);
  zender = service->createCharacteristic(NUS_TX, BLECharacteristic::PROPERTY_NOTIFY);
  zender->addDescriptor(new BLE2902());
  BLECharacteristic* rx = service->createCharacteristic(
      NUS_RX, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  rx->setCallbacks(new Ontvanger(ontvangen));
  service->start();
  BLEDevice::getAdvertising()->addServiceUUID(NUS_SERVICE);
  BLEDevice::getAdvertising()->setScanResponse(true);
  BLEDevice::startAdvertising();
}

void BleStream::verwerk() {
  if (!verbonden) {
    teVersturen = "";
    return;
  }
  if (teVersturen.isEmpty() || millis() - laatstVerstuurd < PAKKET_MS) return;
  laatstVerstuurd = millis();
  size_t n = min(BLE_PAKKET, (size_t)teVersturen.length());
  zender->setValue((uint8_t*)teVersturen.c_str(), n);
  zender->notify();
  teVersturen.remove(0, n);
}

int BleStream::available() {
  if (!ontvangen) return 0;
  return xStreamBufferBytesAvailable(ontvangen) + (volgende >= 0 ? 1 : 0);
}

int BleStream::peek() {
  uint8_t teken;
  if (volgende < 0 && ontvangen && xStreamBufferReceive(ontvangen, &teken, 1, 0) == 1) volgende = teken;
  return volgende;
}

int BleStream::read() {
  int teken = peek();
  volgende = -1;
  return teken;
}

size_t BleStream::write(uint8_t teken) {
  if (!verbonden || teVersturen.length() >= MAX_WACHTRIJ) return 0;
  teVersturen += (char)teken;
  return 1;
}

size_t Uitvoer::write(uint8_t teken) { return write(&teken, 1); }

size_t Uitvoer::write(const uint8_t* data, size_t lengte) {
  Serial.write(data, lengte);
  ble.write(data, lengte);
  return lengte;
}
