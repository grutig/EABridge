#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

/*
 * Project: ElderAid
 * Component: Bridge BLE
 * File: EAbridge
 * Description: Un sistema leggero di allarme remoto basato su ESP32, Android e FastAPI.
 *
 * Copyright: Giorgio L. Rutigliano, 2026, all rights reserved
 *
 * License: CC BY-NC-SA 4.0
 * Attribution-NonCommercial-ShareAlike
 * Commercial use is NOT permitted.
 *
 * This software is provided "as is", without warranty.
 */


// --- Pin RX480E ---
#define PIN_D0 34
#define PIN_D1 35
#define PIN_D2 32
#define PIN_D3 33

// --- blinking LED 
#define LED_PIN 2   

#define BLENAME "BLERC"

// --- BLE ---
BLECharacteristic* pCharacteristic = nullptr;

// --- Heartbeat ---
unsigned long lastHeartbeat = 0;
const unsigned long HEARTBEAT_INTERVAL = 5UL * 60UL * 1000UL; // 5 minuti

// --- Blink LED ---
unsigned long lastBlink = 0;
bool ledState = false;

// --- Funzione invio evento BLE ---
void sendEvent(uint8_t eventType) {
  if (!pCharacteristic) return;

  uint8_t v[1] = { eventType };
  pCharacteristic->setValue(v, 1);
  pCharacteristic->notify();

  Serial.print("[BLE] Event: ");
  Serial.println(eventType);
}

// --- Callback BLE ---
class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) override {
    Serial.println("[BLE] connected");
  }
  void onDisconnect(BLEServer* pServer) override {
    Serial.println("[BLE] disconnected");
    BLEDevice::startAdvertising();
  }
};

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== BLERC Started ===");

  // --- Setup pin RX480E ---
  pinMode(PIN_D0, INPUT);
  pinMode(PIN_D1, INPUT);
  pinMode(PIN_D2, INPUT);
  pinMode(PIN_D3, INPUT);

  Serial.println("[RF] RX480E configured");

  // --- Setup LED ---
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.println("[LED] LED pin inizialized");

  // --- Setup BLE ---
  Serial.println("[BLE] Starting BLE");

  BLEDevice::init(BLENAME);
  BLEDevice::setPower(ESP_PWR_LVL_P7);  // max power

  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  BLEService *pService = pServer->createService("0000aaaa-0000-1000-8000-00805f9b34fb");

  pCharacteristic = pService->createCharacteristic(
      "0000aaab-0000-1000-8000-00805f9b34fb",
      BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
  );

  pCharacteristic->addDescriptor(new BLE2902());

  pService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID("0000aaaa-0000-1000-8000-00805f9b34fb");
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);
  pAdvertising->setMinPreferred(0x12);

  BLEDevice::startAdvertising();

  Serial.println("[BLE] Advertising started");
  Serial.print("[BLE] MAC BLE: ");
  Serial.println(BLEDevice::getAddress().toString().c_str());
}

void loop() {
  unsigned long now = millis();

  // --- Blink LED 
  if (now - lastBlink >= 1000) {
    lastBlink = now;
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
    // Serial.print("*");
  }

  // --- RX480E ---
  if (digitalRead(PIN_D0) == HIGH) {
    Serial.println("[RF] Hit 1");
    sendEvent(1);
    delay(200);
  }

  if (digitalRead(PIN_D1) == HIGH) {
    Serial.println("[RF] Hit 2");
    sendEvent(2);
    delay(200);
  }

  if (digitalRead(PIN_D2) == HIGH) {
    Serial.println("[RF] Hit 3");
    sendEvent(3);
    delay(200);
  }

  if (digitalRead(PIN_D3) == HIGH) {
    Serial.println("[RF] Hit 4");
    sendEvent(4);
    delay(200);
  }

  // --- Heartbeat ---
  if (now - lastHeartbeat >= HEARTBEAT_INTERVAL) {
    lastHeartbeat = now;
    Serial.println("[HB] Heartbeat");
    sendEvent(99);
  }

  delay(10); // to avoid BLE task starvation
}
