// Code of the device SMARTMF-SEN-V4 (DEVICE_SMARTMF_SENSORMODUL), taken over from the hand-written header on 2026-11-25.
// Included by the generated board header at the end of the device block.

#ifndef LED_INIT
    #define LED_INIT() openknx.leds.addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN, PROG_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG);
#endif
