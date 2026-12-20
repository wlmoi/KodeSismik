/*
  ESP32 Button → HTTP POST
  Reference style: RandomNerdTutorials (Rui Santos)
*/

// ===== Libraries =====
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// ===== WiFi Config =====
const char* ssid     = "YOUR_WIFI_SSID";
const char* password = "CHANGE_ME_WIFI_PASSWORD";

// ===== Server Config =====
const char* serverIp   = "192.0.2.10";
const int   serverPort = 8000;
const char* serverPath = "/";
String serverName = "http://" + String(serverIp) + ":" + String(serverPort) + String(serverPath);

// ===== Hardware Setup =====
const int BUTTON_PINS[] = {12, 13, 21, 22};
const int NUM_BUTTONS   = 4;

// Define which buttons are active LOW (true = pressed when LOW)
bool activeLow[NUM_BUTTONS] = {false, false, true, true};
// pin12 & pin13: pulldown → pressed = HIGH → use RISING
// pin21 & pin22: pullup   → pressed = LOW  → use FALLING

volatile bool buttonStates[NUM_BUTTONS] = {false, false, false, false};
volatile bool sendRequired = false;
portMUX_TYPE buttonMux = portMUX_INITIALIZER_UNLOCKED;

// ===== ISR Handler =====
void IRAM_ATTR handleButtonPress(int buttonIndex) {
  taskENTER_CRITICAL_ISR(&buttonMux);
  buttonStates[buttonIndex] = true;   // latch pressed state
  sendRequired = true;                // signal loop to send
  taskEXIT_CRITICAL_ISR(&buttonMux);
}

// Wrappers
void IRAM_ATTR handleButton1() { handleButtonPress(0); }
void IRAM_ATTR handleButton2() { handleButtonPress(1); }
void IRAM_ATTR handleButton3() { handleButtonPress(2); }
void IRAM_ATTR handleButton4() { handleButtonPress(3); }
void (*buttonIsrs[])() = {handleButton1, handleButton2, handleButton3, handleButton4};

// ===== HTTP POST Function =====
void httpPOSTRequest() {
  bool currentButtonStates[NUM_BUTTONS];

  // Copy and clear latched states
  taskENTER_CRITICAL(&buttonMux);
  for (int i = 0; i < NUM_BUTTONS; i++) {
    currentButtonStates[i] = buttonStates[i];
    buttonStates[i] = false;   // reset after capture
  }
  sendRequired = false;        // reset flag
  taskEXIT_CRITICAL(&buttonMux);

  // Check WiFi
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi Disconnected. Reconnecting...");
    connectToWiFi();
    return;
  }

  HTTPClient http;
  StaticJsonDocument<256> doc;

  // Build JSON payload
  for (int i = 0; i < NUM_BUTTONS; i++) {
    doc[String("Button") + (i + 1)] = currentButtonStates[i] ? 1 : 0;
  }
  doc["Time_ms"] = millis();

  String jsonPayload;
  serializeJson(doc, jsonPayload);

  Serial.println("\nHTTP POST Request:");
  Serial.print("Payload: "); Serial.println(jsonPayload);

  http.begin(serverName);
  http.addHeader("Content-Type", "application/json");
  int httpResponseCode = http.POST(jsonPayload);

  if (httpResponseCode > 0) {
    Serial.printf("HTTP Response code: %d\n", httpResponseCode);
    Serial.print("Server Response: "); Serial.println(http.getString());
  } else {
    Serial.printf("Error code: %d\n", httpResponseCode);
  }
  http.end();
}

// ===== WiFi Connect =====
void connectToWiFi() {
  WiFi.begin(ssid, password);
  Serial.println("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to WiFi with IP: ");
  Serial.println(WiFi.localIP());
  Serial.print("Target Server: "); Serial.println(serverName);
}

// ===== Setup =====
void setup() {
  Serial.begin(115200);

  // Configure pins
  pinMode(12, INPUT_PULLDOWN); // pressed = HIGH
  pinMode(13, INPUT_PULLDOWN); // pressed = HIGH
  pinMode(21, INPUT_PULLUP);   // pressed = LOW
  pinMode(22, INPUT_PULLUP);   // pressed = LOW

  // Attach interrupts with correct mode
  for (int i = 0; i < NUM_BUTTONS; i++) {
    int mode = activeLow[i] ? FALLING : RISING;
    attachInterrupt(digitalPinToInterrupt(BUTTON_PINS[i]), buttonIsrs[i], mode);
  }

  connectToWiFi();
  Serial.println("Tombol siap ditekan.");
}

// ===== Loop =====
void loop() {
  if (sendRequired) {
    httpPOSTRequest();
  }
  delay(10);
}
