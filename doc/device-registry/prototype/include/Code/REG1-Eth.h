// Code of the device REG1-Eth (DEVICE_REG1_ETH), taken over from the hand-written header on 2026-11-25.
// Included by the generated board header at the end of the device block.

#define DEVICE_INIT() pinMode(PIN_ETH_RES, OUTPUT); digitalWrite(PIN_ETH_RES, LOW);

#ifndef LED_INIT
    #define LED_INIT() pinMode(REG1_FRONT_PIN7, INPUT); if (digitalRead(REG1_FRONT_PIN7)) { openknx.leds.addLed(new OpenKNX::Led::Serial(0, PROG_LED_PIN, OpenKNX::Led::Color::Red), OpenKNX::Led::LED_TYPE_PROG); openknx.leds.addLed(new OpenKNX::Led::Serial(1, PROG_LED_PIN, OpenKNX::Led::Color::Green), OpenKNX::Led::LED_TYPE_INFO1); openknx.leds.addLed(new OpenKNX::Led::Serial(2, PROG_LED_PIN, OpenKNX::Led::Color::Green), OpenKNX::Led::LED_TYPE_INFO2); openknx.leds.addLed(new OpenKNX::Led::Serial(3, PROG_LED_PIN, OpenKNX::Led::Color::Green), OpenKNX::Led::LED_TYPE_INFO3); } else { openknx.leds.addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN, PROG_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG); openknx.leds.addLed(new OpenKNX::Led::GPIO(INFO1_LED_PIN, INFO1_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_INFO1); openknx.leds.addLed(new OpenKNX::Led::GPIO(INFO2_LED_PIN, INFO2_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_INFO2); openknx.leds.addLed(new OpenKNX::Led::GPIO(INFO3_LED_PIN, INFO3_LED_PIN_ACTIVE_ON, false), OpenKNX::Led::LED_TYPE_INFO3); }
#endif
