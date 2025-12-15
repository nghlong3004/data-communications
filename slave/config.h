#ifndef CONFIG_H
#define CONFIG_H


#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_AHTX0.h>
#include <EEPROM.h>

#include "time.h"
#include "index.h"       
#include "wifi_config.h" 
#define I2C_SDA 26
#define I2C_SCL 25
#define RESET_PIN 0  
#define LED_PIN 22   
#define RELAY_PIN 27 


#define TEMP_THRESHOLD 32

#define EEPROM_SIZE 512
#define SSID_ADDR 0
#define PASS_ADDR 64


const char *ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 7 * 3600;
const int daylightOffset_sec = 0;
const long interval = 2000;


WebServer server(80);
Adafruit_SSD1306 display(128, 64, &Wire, -1);
Adafruit_AHTX0 aht;


float temp = 0.0;
float hum = 0.0;
unsigned long previousMillis = 0;
bool isConfigMode = false; 
unsigned long pressTime = 0;
bool isPressing = false;

#endif
