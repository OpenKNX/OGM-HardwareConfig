#pragma once
/**
 * AB-SmartHouse Hardware definition header file
 *
 * File: Devices.h
 * Hardware: Other
 * Responsible: AB-SmartHouse
 *
 * Defines hardware IO pins and functionalities for the AB-SmartHouse Hardware.
 * Includes pin assignments for LEDs, buttons, serial communication, and other peripherals.
 *
 *
 * More info about the Hardware visit: https://www.OpenKNX.de  https://www.ab-smarthouse.com
 *
 * ATTENTION:
 *    Do not include this file directly.
 *    It will be included by the HardwareConfig.h file.
 */

/************************************************** */
//  Taster
/************************************************** */

#ifdef DEVICE_AB_BUT_GIR
    #define DEVICE_HW_ID 0x2400
    #define DEVICE_THIRD_PARTY // third-party hardware, no OpenKNX support
    #define HW_INFO_LOGO "HardwareConfig/Others/AB-SmartHouse/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_ID "AB-BUT-GIR"
    #define DEVICE_NAME "AB-SmartHouse Push Buttons for Gira"
    #define INFO_LED_PIN 11
    #define INFO_LED_PIN_ACTIVE_ON HIGH
    #define PROG_LED_PIN 10
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 9
    #define SAVE_INTERRUPT_PIN 20
    #define KNX_UART_NUM 0
    #define KNX_UART_TX_PIN 16
    #define KNX_UART_RX_PIN 17
    #define OPENKNX_BUZZER_PIN 25
    #define OPENKNX_VIBRATION_PIN 8
    #define I2C_WIRE Wire
    #define I2C_SDA_PIN 4
    #define I2C_SCL_PIN 5

    #define BUTTON_TOP_LEFT_PIN 12
    #define BUTTON_BOTTOM_LEFT_PIN 3
    #define BUTTON_TOP_RIGHT_PIN 19
    #define BUTTON_BOTTOM_RIGHT_PIN 0


    #define OPENKNX_BI_GPIO_COUNT 4
    #define OPENKNX_BI_GPIO_PINS BUTTON_TOP_LEFT_PIN,BUTTON_BOTTOM_LEFT_PIN,BUTTON_TOP_RIGHT_PIN,BUTTON_BOTTOM_RIGHT_PIN

    #define LED1_R_PIN 15
    #define LED1_G_PIN 13
    #define LED1_B_PIN 14
    #define LED1_ACTIVE_ON LOW

    #define LED2_R_PIN 1
    #define LED2_G_PIN 2
    #define LED2_B_PIN 6
    #define LED2_ACTIVE_ON LOW    

    #define OPENKNX_SLED_COUNT 2
    #define OPENKNX_SLED_IDs 10, 11

    #define DEVICE_INIT()                      \
        pinMode(LED1_R_PIN, INPUT_PULLUP);     \
        pinMode(LED1_G_PIN, INPUT_PULLUP);     \
        pinMode(LED1_B_PIN, INPUT_PULLUP);     \
        pinMode(LED2_R_PIN, INPUT_PULLUP);     \
        pinMode(LED2_G_PIN, INPUT_PULLUP);     \
        pinMode(LED2_B_PIN, INPUT_PULLUP);     

    #define LED_INIT()                                                                                                                                                               \
        openknx.leds.addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN, PROG_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG);                                                              \
        openknx.leds.addLed(new OpenKNX::Led::GPIO(INFO_LED_PIN, INFO_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_INFO1);                                                              \
        openknx.leds.addLed(new OpenKNX::Led::GPIO_RGB(LED1_R_PIN, LED1_G_PIN, LED1_B_PIN, LED1_ACTIVE_ON, OpenKNX::Led::Color::Blue), OpenKNX::Led::LED_TYPE_USER);                 \
        openknx.leds.addLed(new OpenKNX::Led::GPIO_RGB(LED2_R_PIN, LED2_G_PIN, LED2_B_PIN, LED2_ACTIVE_ON, OpenKNX::Led::Color::Blue), OpenKNX::Led::LED_TYPE_USER + 1);             

#endif

#ifdef DEVICE_AB_PRE
    #define DEVICE_AB_PRE_BASE
    #define DEVICE_HW_ID 0x2401
    #define DEVICE_THIRD_PARTY // third-party hardware, no OpenKNX support
    #define HW_INFO_LOGO "HardwareConfig/Others/AB-SmartHouse/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_ID "AB-PRE"
    #define HARDWARE_NAME "AB-PRE"
    #define DEVICE_NAME "AB-SmartHouse Presence MultiSensor"
#endif

#ifdef DEVICE_AB_PRE_MR16
    #define DEVICE_AB_PRE_BASE
    #define DEVICE_HW_ID 0x2402
    #define DEVICE_THIRD_PARTY // third-party hardware, no OpenKNX support
    #define HW_INFO_LOGO "HardwareConfig/Others/AB-SmartHouse/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_ID "AB-PRE-MR16"
    #define HARDWARE_NAME "AB-PRE-MR16"
    #define DEVICE_NAME "AB-SmartHouse Presence MR16"
#endif

#ifdef DEVICE_AB_PRE_WALL
    #define DEVICE_AB_PRE_BASE
    #define DEVICE_HW_ID 0x2403
    #define DEVICE_THIRD_PARTY // third-party hardware, no OpenKNX support
    #define HW_INFO_LOGO "HardwareConfig/Others/AB-SmartHouse/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_ID "AB-PRE-WALL"
    #define HARDWARE_NAME "AB-PRE-WALL"
    #define DEVICE_NAME "AB-SmartHouse Presence Wall"
#endif

#ifdef DEVICE_AB_PRE_WALL_OUT
    #define DEVICE_HW_ID 0x2404
    #define DEVICE_THIRD_PARTY // third-party hardware, no OpenKNX support
    #define HW_INFO_LOGO "HardwareConfig/Others/AB-SmartHouse/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_ID "AB-PRE-WALL-OUT"
    #define HARDWARE_NAME "AB-PRE-WALL-OUT"
    #define DEVICE_NAME "AB-SmartHouse Presence Wall Outside"
    #define PROG_LED_PIN 10
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 9
    #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING
    #define INFO_LED_PIN 11
    #define INFO_LED_PIN_ACTIVE_ON HIGH
    #define KNX_UART_TX_PIN 12
    #define KNX_UART_RX_PIN 13
    #define SAVE_INTERRUPT_PIN 0
    #define I2C_WIRE Wire1
    #define I2C_SDA_PIN 2
    #define I2C_SCL_PIN 3
    #define HF_SERIAL Serial2
    #define HF_SERIAL_SPEED 115200
    #define HF_POWER_PIN 27
    #define HF_UART_TX_PIN 4
    #define HF_UART_RX_PIN 5
    #define PIR_PIN 18
#endif

// Sensormodul auf RP2040 Basis
#ifdef DEVICE_AB_PRE_BASE
    #define PROG_LED_PIN 10
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 9
    #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING
    #define INFO_LED_PIN 11
    #define INFO_LED_PIN_ACTIVE_ON HIGH
    #define PRESENCE_LED_PIN 28
    #define PRESENCE_LED_PIN_ACTIVE_ON HIGH
    #define MOVE_LED_PIN 29
    #define MOVE_LED_PIN_ACTIVE_ON HIGH
    #define KNX_UART_TX_PIN 12
    #define KNX_UART_RX_PIN 13
    #define SAVE_INTERRUPT_PIN 0
    #define I2C_WIRE Wire1
    #define I2C_SDA_PIN 2
    #define I2C_SCL_PIN 3
    #define HF_SERIAL Serial2
    #define HF_SERIAL_SPEED 115200
    #define HF_POWER_PIN 27
    #define HF_UART_TX_PIN 4
    #define HF_UART_RX_PIN 5
    #define PIR_PIN 26
    #define OPENKNX_BI_GPIO_PINS 14, 15
    #define OPENKNX_BI_GPIO_COUNT 2
    #define OPENKNX_BI_ONLEVEL LOW

    #define OPENKNX_SLED_COUNT 2
    #define OPENKNX_SLED_IDs OpenKNX::Led::LED_TYPE_USER, OpenKNX::Led::LED_TYPE_USER+1

    #define DEVICE_INIT()                     \
        pinMode(PRESENCE_LED_PIN, INPUT_PULLUP);   \
        pinMode(MOVE_LED_PIN, INPUT_PULLUP); 

    #define LED_INIT()                        \
        openknx.leds.addLed(new OpenKNX::Led::GPIO(PROG_LED_PIN, PROG_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_PROG); \
        openknx.leds.addLed(new OpenKNX::Led::GPIO(INFO_LED_PIN, INFO_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_INFO1); \
        openknx.leds.addLed(new OpenKNX::Led::GPIO(PRESENCE_LED_PIN, PRESENCE_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_USER); \
        openknx.leds.addLed(new OpenKNX::Led::GPIO(MOVE_LED_PIN, MOVE_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_USER+1);

#endif

#ifdef DEVICE_AB_TOUCH_ROUND_RP2350
    #define DEVICE_HW_ID 0x2405
    #define DEVICE_THIRD_PARTY // third-party hardware, no OpenKNX support
    #define HW_INFO_LOGO "HardwareConfig/Others/AB-SmartHouse/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_ID "AB-TOUCH-ROUND"
    #define HARDWARE_NAME "AB-TOUCH-ROUND"
    #define DEVICE_NAME "AB-SmartHouse Touch Round"
    #define INFO_LED_PIN 11
    #define INFO_LED_PIN_ACTIVE_ON HIGH
    #define PROG_LED_PIN 10
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 9
    #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING

    #define KNX_UART_NUM 0
    #define KNX_UART_TX_PIN 12
    #define KNX_UART_RX_PIN 13

    #define SAVE_INTERRUPT_PIN 0

    #define TOUCH_LEFT_PIN 24
    #define TOUCH_RIGHT_PIN 25

    #define I2C_WIRE Wire1
    #define I2C_SDA_PIN 26
    #define I2C_SCL_PIN 27
#endif

#ifdef DEVICE_AB_SMARTHOUSE_ESP32_P4_1TP
    #define DEVICE_HW_ID 0x2406
    #define DEVICE_THIRD_PARTY // third-party hardware, no OpenKNX support
    #define HW_INFO_LOGO "HardwareConfig/Others/AB-SmartHouse/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_ID "AB-IP-1TP"
    #define HARDWARE_NAME "AB-IP-1TP"
    #define DEVICE_NAME "AB-SmartHouse IP with 1x TP V1.3"

    #define PROG_LED_PIN 19
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define INFO_LED_PIN 20
    #define INFO_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 18
    #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING
    #define SAVE_INTERRUPT_PIN 33
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 11
    #define KNX_UART_TX_PIN 12
    #define KNX_TREQ_PIN 14
    #define KNX_MODE2_PIN 15
    #define KNX_MODE1_PIN 16
    #define KNX_SCK_UC2_PIN 10
    #define KNX_CSB_UC1_PIN 13
    #define KNX_TRIG_PIN 17
    #define KNX_RESETB_PIN 37
    #define KNX_ANAOUT_PIN 32

    #define FRONT_GA_SWT_PIN 0x0100
    #define FRONT_GA_LED_PIN 0x0103
    #define FRONT_PA_SWT_PIN 0x0101
    #define FRONT_PA_LED_PIN 0x0102
    #define FRONT_IP_ACTIVE_LED_PIN 0x0107
    #define FRONT_IP_FAULT_LED_PIN 0x0106
    #define FRONT_TP_ACTIVE_LED_PIN 0x0104
    #define FRONT_TP_FAULT_LED_PIN 0x0105
    #define FRONT_SWT_PIN_ACTIVE_ON LOW
    #define FRONT_LED_PIN_ACTIVE_ON HIGH

    // Info LEDs 2 and 3 on the front GA and PA LEDs (PCA9554).
    #define INFO2_LED_PIN FRONT_GA_LED_PIN
    #define INFO2_LED_PIN_ACTIVE_ON FRONT_LED_PIN_ACTIVE_ON
    #define INFO3_LED_PIN FRONT_PA_LED_PIN
    #define INFO3_LED_PIN_ACTIVE_ON FRONT_LED_PIN_ACTIVE_ON
    #define INFO2_LED_LABEL "GA"
    #define INFO3_LED_LABEL "PA"

    #define OPENKNX_GPIO_NUM 1
    #define OPENKNX_GPIO_TYPES OPENKNX_GPIO_T_PCA9554
    #define OPENKNX_GPIO_ADDRS 0x20
    #define OPENKNX_GPIO_INTS 23

    #define OPENKNX_GPIO_WIRE Wire
    #define OPENKNX_GPIO_SDA 21
    #define OPENKNX_GPIO_SCL 22
    #define OPENKNX_GPIO_CLOCK 400000

    #define ETH_PHY_RST 51

    // NCN5130 communication mode, set by the level of the mode pins at power-up.

    // 9-bit UART-Mode, 19200 bps
    // #define DEVICE_INIT() \
    //     pinMode(KNX_TREQ_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_MODE2_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_MODE1_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_SCK_UC2_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_CSB_UC1_PIN, INPUT_PULLDOWN)

    // NCN5130 interface straps (DEVICE_INIT, NCN5130-D Table 9); SCK/UC2 and CSB/UC1 are chip outputs in SPI mode. MODE1, MODE2 and TREQ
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

    // 8-bit UART-Mode, 19200 bps
    // #define DEVICE_INIT() \
    //     pinMode(KNX_TREQ_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_MODE2_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_MODE1_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_SCK_UC2_PIN, INPUT_PULLUP); \
    //     pinMode(KNX_CSB_UC1_PIN, INPUT_PULLDOWN)

    // 8-bit UART-Mode, 38400 bps
    // #define DEVICE_INIT() \
    //     pinMode(KNX_TREQ_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_MODE2_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_MODE1_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_SCK_UC2_PIN, INPUT_PULLUP); \
    //     pinMode(KNX_CSB_UC1_PIN, INPUT_PULLUP)

    // Analog Mode
    // #define DEVICE_INIT() \
    //     pinMode(KNX_TREQ_PIN, INPUT_PULLUP); \
    //     pinMode(KNX_MODE2_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_MODE1_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_SCK_UC2_PIN, OUTPUT); \
    //     pinMode(KNX_CSB_UC1_PIN, OUTPUT)

    // SPI Master, 125 kbps
    // #define DEVICE_INIT() \
    //     pinMode(KNX_TREQ_PIN, OUTPUT); \
    //     pinMode(KNX_MODE2_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_MODE1_PIN, INPUT_PULLUP); \
    //     pinMode(KNX_SCK_UC2_PIN, OUTPUT); \
    //     pinMode(KNX_CSB_UC1_PIN, OUTPUT)

    // SPI Master, 500 kbps
    // #define DEVICE_INIT() \
    //     pinMode(KNX_TREQ_PIN, OUTPUT); \
    //     pinMode(KNX_MODE2_PIN, INPUT_PULLUP); \
    //     pinMode(KNX_MODE1_PIN, INPUT_PULLDOWN); \
    //     pinMode(KNX_SCK_UC2_PIN, OUTPUT); \
    //     pinMode(KNX_CSB_UC1_PIN, OUTPUT)
#endif

// V1.4 (schematic Rev. 1.4, 2026-11-18): as V1.3 except ANAOUT on GPIO53 (ADC) and RESETB on GPIO32; same front (TOP Rev. 1.1)
#ifdef DEVICE_AB_SMARTHOUSE_ESP32_P4_1TP_V14
    #define DEVICE_HW_ID 0x2407
    #define DEVICE_THIRD_PARTY // third-party hardware, no OpenKNX support
    #define HW_INFO_LOGO "HardwareConfig/Others/AB-SmartHouse/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_ID "AB-IP-1TP-V14"
    #define HARDWARE_NAME "AB-IP-1TP-V14"
    #define DEVICE_NAME "AB-SmartHouse IP with 1x TP V1.4"

    #define PROG_LED_PIN 19
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define INFO_LED_PIN 20
    #define INFO_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 18
    #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING
    #define SAVE_INTERRUPT_PIN 33 // NCN SAVEB
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 11 // NCN SDO/TXD
    #define KNX_UART_TX_PIN 12 // NCN SDI/RXD
    #define KNX_TREQ_PIN 14
    #define KNX_MODE2_PIN 15
    #define KNX_MODE1_PIN 16
    #define KNX_SCK_UC2_PIN 10
    #define KNX_CSB_UC1_PIN 13
    #define KNX_TRIG_PIN 17
    #define KNX_RESETB_PIN 32
    #define KNX_ANAOUT_PIN 53

    #define FRONT_GA_SWT_PIN 0x0100
    #define FRONT_GA_LED_PIN 0x0103
    #define FRONT_PA_SWT_PIN 0x0101
    #define FRONT_PA_LED_PIN 0x0102
    #define FRONT_IP_ACTIVE_LED_PIN 0x0107
    #define FRONT_IP_FAULT_LED_PIN 0x0106
    #define FRONT_TP_ACTIVE_LED_PIN 0x0104
    #define FRONT_TP_FAULT_LED_PIN 0x0105
    #define FRONT_SWT_PIN_ACTIVE_ON LOW
    #define FRONT_LED_PIN_ACTIVE_ON HIGH

    // Info LEDs 2 and 3 on the front GA and PA LEDs (PCA9554).
    #define INFO2_LED_PIN FRONT_GA_LED_PIN
    #define INFO2_LED_PIN_ACTIVE_ON FRONT_LED_PIN_ACTIVE_ON
    #define INFO3_LED_PIN FRONT_PA_LED_PIN
    #define INFO3_LED_PIN_ACTIVE_ON FRONT_LED_PIN_ACTIVE_ON
    #define INFO2_LED_LABEL "GA"
    #define INFO3_LED_LABEL "PA"

    #define OPENKNX_GPIO_NUM 1
    #define OPENKNX_GPIO_TYPES OPENKNX_GPIO_T_PCA9554
    #define OPENKNX_GPIO_ADDRS 0x20
    #define OPENKNX_GPIO_INTS 23

    #define OPENKNX_GPIO_WIRE Wire
    #define OPENKNX_GPIO_SDA 21
    #define OPENKNX_GPIO_SCL 22
    #define OPENKNX_GPIO_CLOCK 400000

    #define ETH_PHY_RST 51

    // NCN5130 interface straps (DEVICE_INIT, NCN5130-D Table 9); SCK/UC2 and CSB/UC1 are chip outputs in SPI mode. MODE1, MODE2 and TREQ
    // have an internal pull-down of 5..28 kOhm in Normal State (Digital Inputs), which a host pull-up cannot outweigh: MODEx
    // are driven. When the chip reads MODEx is not specified: a chip up before the host may stay in UART mode (open, not measured).
    // TPUART_SPI_BAUD=125000 as a build flag selects 125 kbps (TPUart reads the same flag).

    #if defined(TPUART_SPI) && defined(TPUART_SPI_BAUD) && TPUART_SPI_BAUD == 125000
        // SPI, 125 kbps: MODE2 0, MODE1 1
        #define DEVICE_INIT() pinMode(KNX_TREQ_PIN, INPUT_PULLDOWN); pinMode(KNX_MODE2_PIN, OUTPUT); digitalWrite(KNX_MODE2_PIN, LOW); pinMode(KNX_MODE1_PIN, OUTPUT); digitalWrite(KNX_MODE1_PIN, HIGH); pinMode(KNX_SCK_UC2_PIN, INPUT); pinMode(KNX_CSB_UC1_PIN, INPUT)
    #elif defined(TPUART_SPI)
        // SPI, 500 kbps: MODE2 1, MODE1 0
        #define DEVICE_INIT() pinMode(KNX_TREQ_PIN, INPUT_PULLDOWN); pinMode(KNX_MODE2_PIN, OUTPUT); digitalWrite(KNX_MODE2_PIN, HIGH); pinMode(KNX_MODE1_PIN, OUTPUT); digitalWrite(KNX_MODE1_PIN, LOW); pinMode(KNX_SCK_UC2_PIN, INPUT); pinMode(KNX_CSB_UC1_PIN, INPUT)
    #else
        // 9-bit UART, 38400 bps (as AB-IP-1TP): TREQ, MODE2, MODE1, UC2 0, UC1 1 (UC1/UC2 have no internal pull-down)
        #define DEVICE_INIT() pinMode(KNX_TREQ_PIN, INPUT_PULLDOWN); pinMode(KNX_MODE2_PIN, INPUT_PULLDOWN); pinMode(KNX_MODE1_PIN, INPUT_PULLDOWN); pinMode(KNX_SCK_UC2_PIN, INPUT_PULLDOWN); pinMode(KNX_CSB_UC1_PIN, INPUT_PULLUP)
    #endif
#endif

#ifdef DEVICE_AB_SMARTHOUSE_LCP
    #define DEVICE_ID "AB-LCP"
    #define HARDWARE_NAME "AB-LCP"
    #define DEVICE_NAME "AB-SmartHouse Line Coupler"

    #define INFO_LED_PIN 11
    #define INFO_LED_PIN_ACTIVE_ON HIGH
    #define PROG_LED_PIN 10
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 9
    #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING

    #define KNX_UART_NUM 0
    #define KNX_UART_TX_PIN 16
    #define KNX_UART_RX_PIN 17
    #define SAVE_INTERRUPT_PIN 18

    #define KNX2_UART_NUM 1
    #define KNX2_UART_TX_PIN 24
    #define KNX2_UART_RX_PIN 25
    #define SAVE2_INTERRUPT_PIN 23

    #define FRONT_GA_SWT_PIN 0x0100
    #define FRONT_GA_LED_PIN 0x0103
    #define FRONT_PA_SWT_PIN 0x0101
    #define FRONT_PA_LED_PIN 0x0102
    #define FRONT_MASTER_ACTIVE_LED_PIN 0x0107
    #define FRONT_MASTER_FAULT_LED_PIN 0x0106
    #define FRONT_SLAVE_ACTIVE_LED_PIN 0x0104
    #define FRONT_SLAVE_FAULT_LED_PIN 0x0105
    #define FRONT_SWT_PIN_ACTIVE_ON LOW
    #define FRONT_LED_PIN_ACTIVE_ON HIGH

    #define OPENKNX_GPIO_NUM 1
    #define OPENKNX_GPIO_TYPES OPENKNX_GPIO_T_PCA9554
    #define OPENKNX_GPIO_ADDRS 0x20
    #define OPENKNX_GPIO_INTS 0x22

    #define OPENKNX_GPIO_WIRE Wire
    #define OPENKNX_GPIO_SDA 20
    #define OPENKNX_GPIO_SCL 21
    #define OPENKNX_GPIO_CLOCK 400000
#endif