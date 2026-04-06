#ifndef CONFIG_H
#define CONFIG_H

// GPS Pins
#define GPS_RX_PIN 16  // TX
#define GPS_TX_PIN 17  // RX

// TFT Display Pins
#define TFT_CS 15
#define TFT_DC 4
#define TFT_RST 2
#define TFT_MOSI 23
#define TFT_SCK 21

// LoRa Pins
#define LORA_SCK 5
#define LORA_MISO 19
#define LORA_MOSI 27
#define LORA_SS 18
#define LORA_RST 14
#define LORA_DIO0 26

// LoRa Config (RadioLib)
#define LORA_FREQ       433.0      // MHz (ต้องตรง RX)
#define LORA_BW         125.0      // kHz
#define LORA_SF         7          // Spreading Factor (7-12)
#define LORA_CR         5          // Coding Rate (5 = 4/5)
#define LORA_SYNC_WORD  0x12       // ต้องตรง RX
#define LORA_POWER      17         // dBm (สูงสุด ~20)
#define LORA_PREAMBLE   8          // Preamble length

#endif