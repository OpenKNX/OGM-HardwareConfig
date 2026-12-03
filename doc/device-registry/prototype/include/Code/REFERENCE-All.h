// Code of the device REFERENCE-All (hand-written, referenced by reference-all.json "code").
// Included by the generated board header at the end of the device block; only what is code, never a fact.

#define DEVICE_INIT() \
    pinMode(REFHW_VENDOR_SENSOR_GPIO, INPUT);

// a build flag combination that does not fit this board stops the build
#if defined(OPENKNX_EXTFLASH) && defined(OPENKNX_SDCARD)
    #error "REFERENCE-All: external flash and SD card share one SPI"
#endif
