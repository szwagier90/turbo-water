#include "App.h"

App::App(
    ISerial& serial
    , ILcd& lcd
    , IDelay& delay
    , ITimeProvider& timeProvider
    , ISoilMoistureSensor& s_m_sensor
    , IPump& pump
    , IButtonController& button
) :
    serial(serial)
    , lcd(lcd)
    , delay(delay)
    , timeProvider(timeProvider)
    , s_m_sensor(s_m_sensor)
    , pump(pump)
    , button(button)
{}

void App::setup() {
    serial.begin(115200);
    serial.println("SERIAL_INIT");

    lcd.init(4, 5);
    lcd.backlight();
    lcd.print(" PLANT WATERING ");
    lcd.setCursor(0,1);
    lcd.print("     SYSTEM     ");
    serial.println("LCD Initialization");

    button.setDebounceTime(50);
    delay.delay(2000);
    lcd.clear();
};

void App::loop()
{
    int sensorValue;

    button.loop(); // MUST call the loop() function first

    const uint32_t now = timeProvider.millis();

    if(button.isShortPressed())
    {
        sensorValue = s_m_sensor.readRaw();

        if(0 == sensorReadCounter)
            dry = sensorValue;
        else if(1 == sensorReadCounter)
        {
            wet = sensorValue;
            s_m_sensor.calibrate(dry, wet);
        }

        sensorReadCounter++;
    }

    switch(wateringState)
    {
        case WateringState::Idle:
        {
            if (s_m_sensor.isCalibrated())
            {
                if(s_m_sensor.readPercent() < 20)
                {
                    if(pump.isCalibrated())
                    {
                        wateringStartMs = now;
                        pump.on();
                        wateringState = WateringState::Watering;
                    }
                }
                else
                {
                    if(pump.isCalibrated())
                        pump.off();
                }
            }
            break;
        }

        case WateringState::Watering:
        {
            const uint32_t elapsed = now - wateringStartMs;

            if (elapsed >= WATERING_DURATION_MS)
            {
                pump.off();
                cooldownStartMs = now;
                wateringState = WateringState::Cooldown;
            }
            break;
        }

        case WateringState::Cooldown:
        {
            if (s_m_sensor.isCalibrated())
            {
                if(s_m_sensor.readPercent() < 20)
                {
                    if(pump.isCalibrated())
                    {
                        const uint32_t elapsed = now - cooldownStartMs;
                        if (elapsed >= COOLDOWN_DURATION_MS)
                        {
                            wateringStartMs = now;
                            pump.on();
                            wateringState = WateringState::Watering;
                        }
                    }
                }
                else
                {
                    if(pump.isCalibrated())
                        pump.off();
                }
            }
            break;
        }
    }
}
