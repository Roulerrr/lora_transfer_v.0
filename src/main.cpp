// #include <Arduino.h>
// #include <SPI.h>
// #include <RadioLib.h>
// #include <TinyGPS++.h>
// #include "display.h"
// #include "config/config.h"

// // Object SX1276
// SPIClass loraSPI(HSPI);
// SX1276 radio = new Module(LORA_SS, LORA_DIO0, LORA_RST, RADIOLIB_NC, loraSPI);
// // LoRa and GPS objects
// TinyGPSPlus gps;
// HardwareSerial gpsSerial(1);


// // Packet buffer
// uint8_t packet[16];
// uint8_t packetIndex = 0;
// uint8_t counter = 0;


// bool helloSent = false;
// // GPS connection flag
// bool gpsConnected = false;
// unsigned long lastGPSDataTime = 0;

// // Blink control
// unsigned long lastBlinkTime = 0;
// bool blinkState = false;

// uint8_t calculateCRC(uint8_t *data, int length){
//   uint8_t crc = 0;
//   for (int i = 0; i < length; i++)
//     crc += data[i];
//     return crc;
// }

// void setup() {
//   Serial.begin(115200);
//   delay(2000);
//   Serial.println("Initializing GPS and LoRa...");
//   gpsSerial.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
//   loraSPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
//   setupDisplay();


//   for (int i =  0; i < 3; i++) {
//     statusDisplay("Initializing LoRa.");
//     Serial.println("Initializing LoRa.");
//     delay(1000);
//     statusDisplay("Initializing LoRa..");
//     Serial.println("Initializing LoRa..");
//     delay(1000);
//     statusDisplay("Initializing LoRa...");
//     Serial.println("Initializing LoRa...");
//     delay(1000);
//   }

//   int state = radio.begin(
//     LORA_FREQ,
//     LORA_BW,
//     LORA_SF,
//     LORA_CR,
//     LORA_SYNC_WORD,
//     LORA_POWER,
//     LORA_PREAMBLE
//   );

//   if (state == RADIOLIB_ERR_NONE) {
//     statusDisplay("LoRa init succeeded!");
//     Serial.println("LoRa init succeeded!");
//   } else {
//     statusDisplay("LoRa init failed!");
//     Serial.println("LoRa init failed!");
//     while(1);
//   }

//   drawTrackerLayout();
// }

// void loop() {
// // ==============
// // Send Hello Check
// // ==============
// if (!helloSent) {
//   Serial.println("Sending Hello, LoRa!...");
//   int state = radio.transmit("Hello, LoRa!");

//   if (state == RADIOLIB_ERR_NONE) {
//     Serial.println("Hello message sent successfully!");
//     updateLoRa("Hello Sent"); 
//     statusDisplay("Hello Sent!");
//     helloSent = true;

//     delay(2000); // Wait a moment before proceeding
//     drawTrackerLayout(); // Draw the main layout after sending the hello message
//   } else {
//     Serial.print("Failed to send Hello message, code: ");
//     Serial.println(state);
//     statusDisplay("Hello Failed!");
//     delay(2000); // Wait a moment before retrying
//   }
//   return; // Exit the loop to wait for the next iteration
// } 
  
//   // อ่านข้อมูลจาก GPS
//   while (gpsSerial.available()) {
//     gps.encode(gpsSerial.read());
//     // ตรวจว่า GPS module ส่งข้อมูลมา
//     lastGPSDataTime = millis();
//     if (!gpsConnected) {
//       gpsConnected = true;
//       updateGPS("OK");
//       Serial.println("GPS module connected");
//     }
//   }

//   static bool lastGPSState = true;

//   if (millis() - lastGPSDataTime > 5000) {
//     if (lastGPSState != false) {
//       gpsConnected = false;
//       updateGPS("No GPS");
//       Serial.println("No GPS data received for 5 seconds");
//       lastGPSState = false;
//     }
//   } else {
//     lastGPSState = true;
//   }

//   if (gps.location.isUpdated()) {
//     float lat = gps.location.lat();
//     float lon = gps.location.lng();
//     updateGPS("FIX");
//     updateLocation(lat, lon);

//     int32_t lat_i = lat * 1000000;
//     int32_t lon_i = lon * 1000000;

//     packetIndex = 0;

//     packet[packetIndex++] = 0xAA;
//     packet[packetIndex++] = counter++;
//     Serial.print("Counter: ");
//     Serial.println(counter - 1);
//     memcpy(packet + packetIndex, &lat_i, sizeof(int32_t));
//     packetIndex += 4;

//     memcpy(packet + packetIndex, &lon_i, sizeof(int32_t));
//     packetIndex += 4;

//     packet[packetIndex++] = gps.satellites.value();

//     uint8_t crc = calculateCRC(packet, packetIndex);
//     packet[packetIndex++] = crc;

//     // --- Send Data fot RadioLib
//     Serial.print(F("[RadioLib] Sending packet: "));
//     int state = radio.transmit(packet, packetIndex);

//     if (state == RADIOLIB_ERR_NONE) {
//       Serial.println(F("success!"));
//       updateLoRa("Sent OK");
//     } else {
//       Serial.print(F("failed, code "));
//       Serial.println(state);
//       updateLoRa("Sent Failed");
//     }
//   }

//   // ====================
//   // Searching
//   // ====================
//   else if (gpsConnected && !gps.location.isValid()) {
//     if (millis() - lastBlinkTime > 500) {
//       blinkState = !blinkState;
//       lastBlinkTime = millis();

//       if (blinkState) {
//         updateGPS("Searching");
//       } else {
//         updateGPS("         ");
//       }
//     }
//   }
// }



#include <Arduino.h>
#include <SPI.h>
#include <RadioLib.h>
#include <TinyGPS++.h>
#include "display.h"
#include "config/config.h"

// =====================
// LoRa
// =====================
SPIClass loraSPI(HSPI);
SX1276 radio = new Module(LORA_SS, LORA_DIO0, LORA_RST, RADIOLIB_NC, loraSPI);

// =====================
// GPS
// =====================
TinyGPSPlus gps;
HardwareSerial gpsSerial(1);

// =====================
// Packet
// =====================
uint8_t packet[16];
uint8_t packetIndex = 0;
uint8_t counter = 0;

// =====================
// State
// =====================
bool helloSent = false;
bool gpsConnected = false;

unsigned long lastGPSDataTime = 0;
unsigned long lastDisplayUpdate = 0;

// =====================
// CRC
// =====================
uint8_t calculateCRC(uint8_t *data, int length){
  uint8_t crc = 0;
  for (int i = 0; i < length; i++)
    crc += data[i];
  return crc;
}

// =====================
// SETUP
// =====================
void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("Initializing GPS and LoRa...");

  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
  loraSPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);

  setupDisplay();

  statusDisplay("Initializing LoRa...");

  int state = radio.begin(
    LORA_FREQ,
    LORA_BW,
    LORA_SF,
    LORA_CR,
    LORA_SYNC_WORD,
    LORA_POWER,
    LORA_PREAMBLE
  );

  if (state == RADIOLIB_ERR_NONE) {
    statusDisplay("LoRa OK");
    delay(2000);
    Serial.println("LoRa init succeeded!");
  } else {
    statusDisplay("LoRa FAIL");
    Serial.println("LoRa init failed!");
    while(1);
  }

  drawTrackerLayout();
}

// =====================
// LOOP
// =====================
void loop() {

  // =====================
  // HELLO SEND (ครั้งเดียว)
  // =====================
  if (!helloSent) {
    drawTrackerLayout();
    Serial.println("Sending Hello...");
    int state = radio.transmit("Hello, LoRa!");

    if (state == RADIOLIB_ERR_NONE) {
      updateLoRa("Hello Sent");
      Serial.println("Hello Sent");
      // statusDisplay("Hello Sent");
      helloSent = true;

      delay(10000);
      // drawTrackerLayout();
    } else {
      statusDisplay("Hello Fail");
      delay(10000);
    }
    return;
  }

  // =====================
  // READ GPS
  // =====================
  while (gpsSerial.available()) {
    char c = gpsSerial.read();
    gps.encode(c);

    // อัปเดตเฉพาะตอนมี "ข้อมูลจริง"
    if (gps.location.isUpdated()) {
      lastGPSDataTime = millis();
      gpsConnected = true;
    }
  }

  // =====================
  // TIMEOUT GPS
  // =====================
  static bool lastTimeoutState = false;

  if (millis() - lastGPSDataTime > 5000) {
    if (!lastTimeoutState) {
      gpsConnected = false;
      updateGPS("No GPS");
      Serial.println("GPS Timeout");
      lastTimeoutState = true;
    }
  } else {
    lastTimeoutState = false;
  }

  // =====================
  // DISPLAY STATE (update ช้าลง กันจอกระพริบ)
  // =====================
  if (millis() - lastDisplayUpdate > 500) {
    lastDisplayUpdate = millis();

    if (!gpsConnected) {
      updateGPS("No GPS");
    }
    else if (gps.location.isValid()) {
      updateGPS("FIX");

      float lat = gps.location.lat();
      float lon = gps.location.lng();

      updateLocation(lat, lon);

      // =====================
      // PACKET + SEND
      // =====================
      int32_t lat_i = lat * 1000000;
      int32_t lon_i = lon * 1000000;

      packetIndex = 0;

      packet[packetIndex++] = 0xAA;
      packet[packetIndex++] = counter++;

      memcpy(packet + packetIndex, &lat_i, sizeof(int32_t));
      packetIndex += 4;

      memcpy(packet + packetIndex, &lon_i, sizeof(int32_t));
      packetIndex += 4;

      packet[packetIndex++] = gps.satellites.value();

      uint8_t crc = calculateCRC(packet, packetIndex);
      packet[packetIndex++] = crc;

      int state = radio.transmit(packet, packetIndex);

      if (state == RADIOLIB_ERR_NONE) {
        updateLoRa("Sent OK");
        Serial.println("LoRa Sent OK");
      } else {
        updateLoRa("Send Fail");
        Serial.println("LoRa Send Fail");
      }
    }
    else {
      updateGPS("Searching");
    }
  }
}