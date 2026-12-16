#pragma once
#include <Arduino.h>
#include <freertos/stream_buffer.h>

// Seriele verbinding over Bluetooth LE (Nordic UART Service). Gedraagt zich als een gewone Stream,
// zodat SerialCommands er net zo mee werkt als met de USB-poort.
class BleStream : public Stream {
 public:
  void begin(const char* naam);
  void verwerk();   // verstuurt gebufferde tekst, oproepen in loop()

  int available() override;
  int read() override;
  int peek() override;
  size_t write(uint8_t teken) override;
  using Print::write;

 private:
  StreamBufferHandle_t ontvangen = nullptr;
  int volgende = -1;   // vooruit gelezen teken voor peek()
  String teVersturen;
  uint32_t laatstVerstuurd = 0;
};

// Stuurt alle uitvoer naar USB en naar Bluetooth.
class Uitvoer : public Print {
 public:
  size_t write(uint8_t teken) override;
  size_t write(const uint8_t* data, size_t lengte) override;
};

// Maakt de invoer gelijk voor alle terminals: hoofdletters worden kleine letters en CR wordt LF.
class Invoer : public Stream {
 public:
  explicit Invoer(Stream& bron) : bron(bron) {}
  int available() override { return bron.available(); }
  int read() override { return vertaal(bron.read()); }
  int peek() override { return vertaal(bron.peek()); }
  size_t write(uint8_t teken) override { return bron.write(teken); }

 private:
  Stream& bron;
  static int vertaal(int teken) { return teken == '\r' ? '\n' : teken < 0 ? teken : tolower(teken); }
};

extern BleStream ble;
extern Uitvoer uit;
