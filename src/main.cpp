#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <U8g2lib.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define SENSOR_PIN D5
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1  // no reset pin on 4-pin modules


U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(
    U8G2_R0, U8X8_PIN_NONE
);
OneWire oneWire(SENSOR_PIN);
DallasTemperature sensors(&oneWire);


// put function declarations here:
int myFunction(int, int);

void setup() {
    Serial.begin(115200);
    Wire.begin(D2, D1);

    display.begin();
    display.setContrast(255);
    display.clearBuffer();
    display.setFont(u8g2_font_ncenB14_tr);
    display.drawStr(0, 30, "Temperature");
    display.sendBuffer();

    sensors.begin();  

    Serial.print("Sensors found: ");
    Serial.println(sensors.getDeviceCount());
}

void loop() {
    display.clearBuffer();
    sensors.requestTemperatures();

    float temp = sensors.getTempCByIndex(0);

    display.setFont(u8g2_font_6x12_tr);
    display.drawStr(28, 12, "OUTSIDE TEMP");

    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%.1f", temp);

    display.setFont(u8g2_font_logisoso24_tf);

    int width = display.getStrWidth(buffer);
    int x = (128 - width - 22) / 2;

    display.drawStr(x, 44, buffer);
    display.drawCircle(x + width + 5, 23, 2);

    display.setFont(u8g2_font_helvB12_tr);
    display.drawStr(x + width + 10, 35, "C");

    display.sendBuffer();

    delay(10000);
}