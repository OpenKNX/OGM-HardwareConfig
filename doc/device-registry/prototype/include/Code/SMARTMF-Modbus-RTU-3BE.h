// Code of the device SMARTMF-Modbus-RTU-3BE (DEVICE_SMARTMF_MODBUS_RTU_3BE), taken over from the hand-written header on 2026-11-25.
// Included by the generated board header at the end of the device block.

#ifndef LED_INIT
    #define LED_INIT() openknx.leds.addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN, PROG_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG); openknx.leds.addLed(new OpenKNX::Led::GPIO(INFO1_LED_PIN, INFO1_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_INFO1); openknx.leds.addLed(new OpenKNX::Led::GPIO(SMARTMF_LED01, LOW, false), OpenKNX::Led::LED_TYPE_USER + 1); openknx.leds.addLed(new OpenKNX::Led::GPIO(SMARTMF_LED02, LOW, false), OpenKNX::Led::LED_TYPE_USER + 2); openknx.leds.addLed(new OpenKNX::Led::GPIO(SMARTMF_LED03, LOW, false), OpenKNX::Led::LED_TYPE_USER + 3); openknx.leds.addLed(new OpenKNX::Led::GPIO(SMARTMF_LED04, LOW, false), OpenKNX::Led::LED_TYPE_USER + 4); openknx.leds.addLed(new OpenKNX::Led::GPIO(SMARTMF_LED05, LOW, false), OpenKNX::Led::LED_TYPE_USER + 5);
#endif
