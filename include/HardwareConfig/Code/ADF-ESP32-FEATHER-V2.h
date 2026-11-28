// Code of the device ADF-ESP32-FEATHER-V2 (DEVICE_ADAFRUIT_ESP32_FEATHER_V2), taken over from the hand-written header on 2026-11-25.
// Included by the generated board header at the end of the device block.

#ifdef PROG_LED_PIN2
    #define PROG_LED2_INIT() openknx.leds.addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN2, PROG_LED_PIN2_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG);
#else
    #define PROG_LED2_INIT() 
#endif

#ifdef PROG_LED_PIN3
    #define PROG_LED3_INIT() openknx.leds.addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN3, PROG_LED_PIN3_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG);
#else
    #define PROG_LED3_INIT() 
#endif

#ifndef LED_INIT
    #define OPENKNX_SERIALLED_ENABLE
    #define LED_INIT() pinMode(OPENKNX_SERIALLED_POWER_PIN, OUTPUT); digitalWrite(OPENKNX_SERIALLED_POWER_PIN, HIGH); openknx.leds.addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN, PROG_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG); openknx.leds.addLed(new OpenKNX::Led::Serial(0, OPENKNX_SERIALLED_PIN, OpenKNX::Led::Color::Green), OpenKNX::Led::LED_TYPE_INFO1); PROG_LED2_INIT() PROG_LED3_INIT()
#endif
