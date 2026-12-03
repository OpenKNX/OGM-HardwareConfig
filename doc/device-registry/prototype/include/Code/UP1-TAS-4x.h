// Code of the device UP1-TAS-4x (DEVICE_UP1_TAS_4X), taken over from the hand-written header on 2026-11-25.
// Included by the generated board header at the end of the device block.

#define DEVICE_INIT() pinMode(LED1_R_PIN, INPUT_PULLUP); pinMode(LED1_G_PIN, INPUT_PULLUP); pinMode(LED1_B_PIN, INPUT_PULLUP); pinMode(LED2_R_PIN, INPUT_PULLUP); pinMode(LED2_G_PIN, INPUT_PULLUP); pinMode(LED2_B_PIN, INPUT_PULLUP); pinMode(LED1_EXT_R_PIN, INPUT_PULLUP); pinMode(LED1_EXT_G_PIN, INPUT_PULLUP); pinMode(LED1_EXT_B_PIN, INPUT_PULLUP); pinMode(LED2_EXT_R_PIN, INPUT_PULLUP); pinMode(LED2_EXT_G_PIN, INPUT_PULLUP); pinMode(LED2_EXT_B_PIN, INPUT_PULLUP);

#ifndef LED_INIT
    #define LED_INIT() openknx.leds.addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN, PROG_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG); openknx.leds.addLed(new OpenKNX::Led::GPIO_RGB(LED1_R_PIN, LED1_G_PIN, LED1_B_PIN, LED1_ACTIVE_ON, OpenKNX::Led::Color::Blue), OpenKNX::Led::LED_TYPE_USER); openknx.leds.addLed(new OpenKNX::Led::GPIO_RGB(LED2_R_PIN, LED2_G_PIN, LED2_B_PIN, LED1_ACTIVE_ON, OpenKNX::Led::Color::Blue), OpenKNX::Led::LED_TYPE_USER + 1); openknx.leds.addLed(new OpenKNX::Led::GPIO_RGB(LED1_EXT_R_PIN, LED1_EXT_G_PIN, LED1_EXT_B_PIN, LED1_ACTIVE_ON, OpenKNX::Led::Color::Blue), OpenKNX::Led::LED_TYPE_USER + 2); openknx.leds.addLed(new OpenKNX::Led::GPIO_RGB(LED2_EXT_R_PIN, LED2_EXT_G_PIN, LED2_EXT_B_PIN, LED1_ACTIVE_ON, OpenKNX::Led::Color::Blue), OpenKNX::Led::LED_TYPE_USER + 3);
#endif
