#include <SPI.h>
#include <LoRa.h>
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// Constructor for your 1.3" SH1106 OLED (Hardware I2C on ESP8266: SDA=4/D2, SCL=5/D1)
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

// LoRa Pins for ESP8266 (Polling mode set to -1 to free up pins)
#define ss 15    // D8
#define rst 0    // D3
#define dio0 -1  // Polling mode (no interrupt pin needed)

// Local I/O Pins for Node B
#define TRIG_PIN 16 // D0
#define ECHO_PIN 3  // RX
#define LED_PIN 2   // D4 (Warning LED / Buzzer relay)

unsigned long lastTriggerTime = 0;
const long coolDownInterval = 5000; 

void updateDisplayNormal() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tr);
  u8g2.drawStr(6, 14, "Pumpkin Pole B");
  u8g2.drawStr(6, 32, "System Armed & Safe");
  u8g2.sendBuffer();
}

void setup() {
  // Start I2C bus on ESP8266 default pins (SDA=4/D2, SCL=5/D1)
  Wire.begin(4, 5);
  u8g2.begin();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tr);
  u8g2.drawStr(6, 14, "Pumpkin Node B");
  u8g2.sendBuffer();
  delay(1000);

  SPI.begin(); 
  LoRa.setPins(ss, rst, dio0);

  if (!LoRa.begin(433E6)) {
    u8g2.clearBuffer();
    u8g2.drawStr(6, 14, "LoRa Init Failed!");
    u8g2.sendBuffer();
    while (1);
  }
  
  // Set sync word to match Node A
  LoRa.setSyncWord(0x34);

  updateDisplayNormal();
}

void loop() {
  // --- 1. RECEIVE: Check if Node A sent an alert ---
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    while (LoRa.available()) {
      LoRa.read();
    }
    
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_6x12_tr);
    u8g2.drawStr(6, 14, "! CAUTION !");
    u8g2.drawStr(6, 32, "VEHICLE AHEAD");
    u8g2.sendBuffer();
    
    digitalWrite(LED_PIN, HIGH);
    delay(4500); 
    digitalWrite(LED_PIN, LOW);
    
    updateDisplayNormal();
    return;
  }

  // --- 2. TRANSMIT: Check local ultrasonic sensor ---
  long duration;
  float distance;

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000); 
  distance = duration * 0.034 / 2;

  // Trigger if vehicle is between 5cm and 10cm
  if (distance >= 5.0 && distance <= 10.0) {
    if (millis() - lastTriggerTime > coolDownInterval) {
      lastTriggerTime = millis();

      u8g2.clearBuffer();
      u8g2.setFont(u8g2_font_6x12_tr);
      u8g2.drawStr(6, 14, "! DETECTED !");
      u8g2.drawStr(6, 32, "Sending Alert...");
      u8g2.sendBuffer();

      digitalWrite(LED_PIN, HIGH);

      // Broadcast alert to Node A
      LoRa.beginPacket();
      LoRa.print("PUMPKIN_ALERT");
      LoRa.endPacket();

      delay(2000);
      digitalWrite(LED_PIN, LOW);
      updateDisplayNormal();
    }
  }

  delay(50); 
}
