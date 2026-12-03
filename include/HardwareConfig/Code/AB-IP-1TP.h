// Code of the device AB-IP-1TP (DEVICE_AB_SMARTHOUSE_ESP32_P4_1TP), taken over from the hand-written header on 2026-11-25.
// Included at the end of the device block by Others/AB-SmartHouse/Devices.h and by the generated board header.
// NCN5130 interface straps (NCN5130-D Table 9); SCK/UC2 and CSB/UC1 are chip outputs in SPI mode. MODE1, MODE2 and TREQ
// have an internal pull-down of 5..28 kOhm in Normal State (Digital Inputs), which the host's internal pull-up cannot
// outweigh: MODEx are driven. When the chip reads MODEx is not specified: a chip up before the host may stay in UART mode
// (open, not measured).
// TPUART_SPI_BAUD=125000 as a build flag selects 125 kbps (TPUart reads the same flag).

#if defined(TPUART_SPI) && defined(TPUART_SPI_BAUD) && TPUART_SPI_BAUD == 125000
    // SPI, 125 kbps: MODE2 0, MODE1 1
    #define DEVICE_INIT() pinMode(KNX_TREQ_PIN, INPUT_PULLDOWN); pinMode(KNX_MODE2_PIN, OUTPUT); digitalWrite(KNX_MODE2_PIN, LOW); pinMode(KNX_MODE1_PIN, OUTPUT); digitalWrite(KNX_MODE1_PIN, HIGH); pinMode(KNX_SCK_UC2_PIN, INPUT); pinMode(KNX_CSB_UC1_PIN, INPUT)
#elif defined(TPUART_SPI)
    // SPI, 500 kbps: MODE2 1, MODE1 0
    #define DEVICE_INIT() pinMode(KNX_TREQ_PIN, INPUT_PULLDOWN); pinMode(KNX_MODE2_PIN, OUTPUT); digitalWrite(KNX_MODE2_PIN, HIGH); pinMode(KNX_MODE1_PIN, OUTPUT); digitalWrite(KNX_MODE1_PIN, LOW); pinMode(KNX_SCK_UC2_PIN, INPUT); pinMode(KNX_CSB_UC1_PIN, INPUT)
#else
    // 9-bit UART, 38400 bps: TREQ, MODE2, MODE1, UC2 0, UC1 1 (UC1/UC2 have no internal pull-down)
    #define DEVICE_INIT() pinMode(KNX_TREQ_PIN, INPUT_PULLDOWN); pinMode(KNX_MODE2_PIN, INPUT_PULLDOWN); pinMode(KNX_MODE1_PIN, INPUT_PULLDOWN); pinMode(KNX_SCK_UC2_PIN, INPUT_PULLDOWN); pinMode(KNX_CSB_UC1_PIN, INPUT_PULLUP)
#endif
