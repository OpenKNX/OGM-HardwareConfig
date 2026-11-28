#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REFERENCE_LEDS
    #define DEVICE_HW_ID 0xF001
    #define DEVICE_ID "REFERENCE-Leds"
    #define DEVICE_NAME "OpenKNX Reference LEDs"
    #ifndef PROG_LED_PIN
        #define PROG_LED_PIN 13
        #ifndef PROG_LED_PIN_ACTIVE_ON
            #define PROG_LED_PIN_ACTIVE_ON HIGH
        #endif
    #endif
    #define PROG_BUTTON_PIN 0
    #define PROG_BUTTON_PIN_MODE INPUT_PULLUP
    #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING
    #define INFO1_LED_PIN 15
    #define INFO1_LED_PIN_ACTIVE_ON HIGH
    #define INFO1_LED_LABEL "Status"
    #define INFO2_LED_PIN 0
    #define INFO2_LED_COLOR OpenKNX::Led::Color::Green
    #define INFO2_LED_LABEL "Kette"
    #define INFO2_LED_BRIGHTNESS 50
    #define OPENKNX_SERIALLED_ENABLE
    #define OPENKNX_SERIALLED_PIN 21
    #define OPENKNX_SERIALLED_NUM 1
    #define LED_INIT() \
        openknx.leds.addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN, PROG_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG); \
        openknx.leds.addLed(new OpenKNX::Led::GPIO(INFO1_LED_PIN, INFO1_LED_PIN_ACTIVE_ON, false), OpenKNX::Led::LED_TYPE_INFO1); \
        openknx.leds.addLed(new OpenKNX::Led::Serial(INFO2_LED_PIN, OPENKNX_SERIALLED_PIN, INFO2_LED_COLOR), OpenKNX::Led::LED_TYPE_INFO2); \
        openknx.leds.addLed(new OpenKNX::Led::GPIO_RGB(16, 17, 18, LOW, OpenKNX::Led::Color::Blue), OpenKNX::Led::LED_TYPE_USER + 0);
#endif
