#ifndef SENSOR_DISPLAY_H
#define SENSOR_DISPLAY_H

void readSensor()
{
    sensors_event_t humidity, temp_event;
    aht.getEvent(&humidity, &temp_event);
    if (isnan(temp_event.temperature) || isnan(humidity.relative_humidity))
    {
    }
    else
    {
        temp = temp_event.temperature;
        hum = humidity.relative_humidity;
    }
}

void updateOLED()
{
    struct tm timeinfo;
    bool timeSynced = getLocalTime(&timeinfo);

    display.clearDisplay();

    if (timeSynced)
    {
        display.setTextSize(2);
        display.setCursor(34, 1);
        if (timeinfo.tm_hour < 10)
            display.print("0");
        display.print(timeinfo.tm_hour);
        display.print(":");
        if (timeinfo.tm_min < 10)
            display.print("0");
        display.print(timeinfo.tm_min);
    }
    else
    {
        display.setTextSize(1);
        display.setCursor(25, 4);
        display.print("Dang cap nhat...");
    }

    display.drawLine(0, 17, 128, 17, SSD1306_WHITE);
    display.drawLine(64, 17, 64, 64, SSD1306_WHITE);

    display.setTextSize(2);
    display.setCursor(10, 25);
    display.print((int)temp);
    display.setTextSize(1);
    display.print("o");
    display.setTextSize(2);
    display.print("C");

    display.setTextSize(1);
    display.setCursor(8, 48);
    display.print("NHIET DO");

    display.setTextSize(2);
    display.setCursor(74, 25);
    display.print((int)hum);
    display.print("%");

    display.setTextSize(1);
    display.setCursor(80, 48);
    display.print("DO AM");

    display.display();
}

#endif
