#include "config.h"
#include "sensor_display.h"
#include "wifi_mode.h"
#include "modbus_tcp.h"

void setup()
{
  Serial.begin(115200);
  EEPROM.begin(EEPROM_SIZE);

  pinMode(RESET_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  Wire.begin(I2C_SDA, I2C_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println(F("Lỗi OLED"));
    display.println("Modbus Port: 502");
  }
  else
  {
    display.setTextColor(WHITE);
  }
  if (!aht.begin())
  {
    Serial.println("Lỗi AHT30");
  }

  String saved_ssid = readString(SSID_ADDR);
  String saved_pass = readString(PASS_ADDR);

  if (saved_ssid.length() > 1)
  {
    WiFi.mode(WIFI_STA);
    WiFi.begin(saved_ssid.c_str(), saved_pass.c_str());

    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(1);
    display.println("Dang ket noi Wifi...");
    display.println(saved_ssid);
    display.display();

    int retries = 0;
    while (WiFi.status() != WL_CONNECTED && retries < 20)
    {
      delay(500);
      Serial.print(".");
      retries++;
    }

    if (WiFi.status() == WL_CONNECTED)
    {
      configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

      display.clearDisplay();
      display.setCursor(0, 0);
      display.println("Wifi OK!");
      display.println("IP:");
      display.println(WiFi.localIP());
      display.println("Modbus Port: 502");
      display.display();
      delay(3000);

      setupNormalMode();
      setupModbusTCP();
    }
    else
    {
      setupConfigMode();
    }
  }
  else
  {
    setupConfigMode();
  }
}

void loop()
{
  server.handleClient();

  int btnState = digitalRead(RESET_PIN);
  if (btnState == LOW)
  {
    if (!isPressing)
    {
      isPressing = true;
      pressTime = millis();
    }
    if (millis() - pressTime > 5000)
    {
      display.clearDisplay();
      display.setCursor(0, 20);
      display.setTextSize(2);
      display.print("RESETING...");
      display.display();
      digitalWrite(LED_PIN, HIGH);

      clearEEPROM();
      delay(1000);
      ESP.restart();
    }
  }
  else
  {
    isPressing = false;
    digitalWrite(LED_PIN, LOW);
  }

  if (!isConfigMode)
  {
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= interval)
    {
      previousMillis = currentMillis;
      readSensor();
      updateOLED();
    }
  }

  if (temp > TEMP_THRESHOLD || btnState == LOW || modbusRelayControl)
  {
    digitalWrite(RELAY_PIN, HIGH);
  }
  else
  {
    digitalWrite(RELAY_PIN, LOW);
  }

  if (!isConfigMode)
  {
    handleModbusTCP();
  }
}