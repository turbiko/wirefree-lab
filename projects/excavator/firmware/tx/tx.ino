#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <cstring>
#include "secrets.h"

constexpr uint8_t LED_PIN = D2;
constexpr uint8_t CHANNEL = 6;
struct Packet {
    uint32_t sequence;
    uint32_t uptime_ms;
};
static_assert(sizeof(Packet) == 8);

void checkError(esp_err_t result, const char* operation) {
    if (result != ESP_OK) {
        Serial.printf("ERROR: %s: %s\r\n", operation, esp_err_to_name(result));
        while (true) delay(1000);
    }
}

void blinkLED(uint8_t count, uint32_t duration) {
    for (uint8_t i = 0; i < count; ++i) {
        digitalWrite(LED_PIN, HIGH);
        delay(duration);
        digitalWrite(LED_PIN, LOW);
        delay(duration);
    }
}

const uint8_t PEER_MAC[6] = {0x10, 0xBD, 0xA3, 0xB0, 0xDC, 0x70};
constexpr uint32_t SEND_INTERVAL = 5000;
uint32_t sequence = 0;
uint32_t lastSend = 0;

void setup() {
    Serial.begin(115200);
    delay(1500);
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);
    // XIAO ESP32-C6 internal antenna selection.
    pinMode(3, OUTPUT);
    digitalWrite(3, LOW);
    pinMode(14, OUTPUT);
    digitalWrite(14, LOW);
    delay(100);
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);
    checkError(esp_wifi_set_channel(CHANNEL, WIFI_SECOND_CHAN_NONE), "Set channel");
    checkError(esp_now_init(), "ESP-NOW init");
    checkError(esp_now_set_pmk(PMK), "Set PMK");
    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, PEER_MAC, 6);
    memcpy(peer.lmk, LMK, 16);
    peer.channel = CHANNEL;
    peer.ifidx = WIFI_IF_STA;
    peer.encrypt = true;
    checkError(esp_now_add_peer(&peer), "Add encrypted peer");
    Serial.println("Secure ESP-NOW initialized");
    Serial.println("Role: TX");
    Serial.print("MAC: ");
    Serial.println(WiFi.macAddress());
    Serial.println("Channel: 6");
    Serial.println("Encryption: enabled");
}

void loop() {
    const uint32_t now = millis();
    if (now - lastSend >= SEND_INTERVAL) {
        lastSend = now;
        Packet packet{++sequence, now};
        esp_err_t result = esp_now_send(PEER_MAC,
            reinterpret_cast<const uint8_t*>(&packet), sizeof(packet));
        if (result == ESP_OK) {
            Serial.printf("TX: packet #%lu queued\r\n", static_cast<unsigned long>(sequence));
            blinkLED(1, 500);
        } else {
            Serial.printf("TX ERROR: %s\r\n", esp_err_to_name(result));
        }
    }
    delay(10);
}
