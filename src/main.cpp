#include <Arduino.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <ESP8266WiFi.h>
#include <ESP8266WiFiMulti.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>

#include "config.h"

#define FASTLED_ESP8266_RAW_PIN_ORDER
#include <FastLED.h>
#define NUM_LEDS 8
#define DATA_PIN D4

#define DEBUG 1


ESP8266WiFiMulti WiFiMulti;

CHSV leds[NUM_LEDS];
plan p;
env e;
unsigned long previousMillis = 0;
const long interval = 10;

void load_plan() {
  Serial.print("Connecting to network");
  WiFi.mode(WIFI_STA);
  WiFiMulti.addAP(WIFI_SSID, WIFI_PASS);
  while (WiFiMulti.run() != WL_CONNECTED) {
    Serial.print(".");
    delay(100);
  }

  Serial.println();

  if (WiFiMulti.run() == WL_CONNECTED) {
    BearSSL::WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    Serial.printf("Loading plan from %s...\n", PLAN_URL);
    http.begin(client, PLAN_URL);
    int httpCode = http.GET();
    Serial.printf("HTTP response code: %d\n", httpCode);

    if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        Serial.println(payload);
        // TODO parse plan
    }
    http.end();
  }
}

void setup() {
  Serial.begin(9600);
  Serial.println();
  Serial.println();

  Serial.printf("Waiting before startup");
  for (uint8_t t = 4; t > 0; t--) {
      Serial.printf(".");
      Serial.flush();
      delay(100);
  }
  Serial.println();

  FastLED.addLeds<WS2811, DATA_PIN>(leds, NUM_LEDS);
  fill_solid(leds, NUM_LEDS, CRGB(255, 255, 255));
  FastLED.show();

  randomSeed(micros());

  Serial.printf("Initialization complete\n\n");
}

void tick() {
  // check all conditions, run matching actions
  for (const check& c: p.checks) {
    eval_check(c, &e);
  }

  // apply all deltas
  for (int pixel = 0; pixel < e.deltas.size(); pixel++) {
    // update HSV
  }

  FastLED.show();
}

void loop() {
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;
        tick();
    }
}
