// Code of the device UP1-PM-HF (DEVICE_UP1_PM_HF), taken over from the hand-written header on 2026-11-25.
// Included by the generated board header at the end of the device block.

#define DEVICE_INIT() pinMode(RED_LED_PIN, INPUT_PULLUP); pinMode(GREEN_LED_PIN, INPUT_PULLUP); pinMode(BLUE_LED_PIN, INPUT_PULLUP);

#ifndef LED_INIT
    #define LED_INIT() openknx.leds.addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN, PROG_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG); openknx.leds.addLed(new OpenKNX::Led::GPIO_RGB(RED_LED_PIN, GREEN_LED_PIN, BLUE_LED_PIN, RED_LED_PIN_ACTIVE_ON, OpenKNX::Led::Color::Blue), OpenKNX::Led::LED_TYPE_USER);
#endif
