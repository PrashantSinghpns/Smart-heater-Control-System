#include <Arduino.h>
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "thermostat.h"

using heater::State;
constexpr int relay = 26, red = 13, green = 25, buzzer = 27;
constexpr int segments[] = {2, 4, 5, 12, 14, 15, 16, 17, 19, 23};
constexpr int relayOn = LOW; // Wokwi COM to NO with default transistor
DHT sensor(18, DHT22);
LiquidCrystal_I2C display(0x27, 16, 2);
QueueHandle_t readings;
State state = State::Waiting;

void sample(void *) {
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(2200));
        float c = sensor.readTemperature();
        xQueueOverwrite(readings, &c);
    }
}

void setup() {
    pinMode(relay, OUTPUT);
    digitalWrite(relay, !relayOn);
    for (int pin : segments) {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);
    }
    pinMode(red, OUTPUT);
    pinMode(green, OUTPUT);
    pinMode(buzzer, OUTPUT);
    Serial.begin(115200);
    sensor.begin();
    Wire.begin(21, 22);
    display.init();
    display.backlight();
    display.print("Waiting for DHT");
    readings = xQueueCreate(1, sizeof(float));
    if (!readings || xTaskCreate(sample, "DHT", 4096, nullptr, 2, nullptr) != pdPASS) {
        digitalWrite(red, HIGH);
        display.clear();
        display.print("Startup failed");
        Serial.println("Sensor task unavailable");
        for (;;) delay(1000);
    }
}

void loop() {
    float c = NAN;
    if (xQueueReceive(readings, &c, pdMS_TO_TICKS(5000)) != pdTRUE) c = NAN;
    state = heater::next(state, c);
    bool heat = state == State::Heating;
    bool alarm = state == State::Overheat || state == State::Fault;
    digitalWrite(relay, heat ? relayOn : !relayOn);
    digitalWrite(red, alarm);
    digitalWrite(green, !alarm);
    if (alarm) tone(buzzer, 500);
    else noTone(buzzer);
    int count = heater::bars(state, c);
    for (int i = 0; i < 10; ++i) digitalWrite(segments[i], i < count);

    const char *label = heat ? "HEATING" : state == State::Idle ? "IDLE" :
                        state == State::Overheat ? "OVERHEAT" : "SENSOR FAULT";
    display.setCursor(0, 0);
    display.print("Temp: ");
    if (c >= -40 && c <= 80) display.print(c, 1);
    else display.print("--");
    display.print(" C      ");
    display.setCursor(0, 1);
    display.print(label);
    display.print("         ");
    Serial.printf("temperature_c=%.1f state=%s bars=%d\n", c, label, count);
}
