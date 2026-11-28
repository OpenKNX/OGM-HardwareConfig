// Code of the device REG2-ESP-V1-DD (DEVICE_REG2_ESP_S3_PICO_V1_DD), taken over from the hand-written header on 2026-11-25.
// Included by the generated board header at the end of the device block.

#define DEVICE_INIT() pinMode(ETH_PHY_RST, OUTPUT), digitalWrite(ETH_PHY_RST, LOW);

#ifndef LED_INIT
    #define LED_INIT() do { addLed(new OpenKNX::Led::GPIO(13, HIGH), OpenKNX::Led::LED_TYPE_PROG); addLed(new OpenKNX::Led::GPIO(FRONT_CTRL_LED1_R, HIGH), OpenKNX::Led::LED_TYPE_INFO1); addLed(new OpenKNX::Led::GPIO(FRONT_CTRL_LED2_G, HIGH), OpenKNX::Led::LED_TYPE_INFO2); addLed(new OpenKNX::Led::Serial(0, NEOPIX_LED_PIN, OPENKNX_SERIALLED_COLOR_GREEN), OpenKNX::Led::LED_TYPE_INFO3); } while (0)
#endif
