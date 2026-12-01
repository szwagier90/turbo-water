#ifndef APP_H
#define APP_H

#include "ISerial.h"
#include "ILcd.h"
#include "IDelay.h"
#include "ITimeProvider.h"
#include "ISoilMoistureSensor.h"
#include "IPump.h"
#include "IButtonController.h"

class App
{
public:
    App(
        ISerial& serial
        , ILcd& lcd
        , IDelay& delay
        , ITimeProvider& timeProvider
        , ISoilMoistureSensor& s_m_sensor
        , IPump& pump
        , IButtonController& button
    );
    void setup();
    void loop();

private:
    enum class WateringState
    {
        Idle
        , Watering
    };

    ISerial& serial;
    ILcd& lcd;
    IDelay& delay;
    ITimeProvider& timeProvider;
    ISoilMoistureSensor& s_m_sensor;
    IPump& pump;
    IButtonController& button;

    short sensorReadCounter = 0;
    int dry;
    int wet;

    WateringState wateringState = WateringState::Idle;

    static constexpr uint32_t WATERING_DURATION_MS = 1000;
    static constexpr uint32_t COOLDOWN_DURATION_MS = 3000;

    bool wateringCompleted = false;
    uint32_t wateringStartMs = 0;
    uint32_t cooldownStartMs = 0;
};

#endif // APP_H
