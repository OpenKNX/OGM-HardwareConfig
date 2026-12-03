#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_UP1_GW_UART
    #define DEVICE_HW_ID 0x1220
    #define DEVICE_ID "UP1-GW-UART"
    #define DEVICE_NAME "OpenKNX UP1 UART Gateway"
    #define HW_INFO_TEXT "KNX-TP-Unterputzgerät mit isolierter Universal-Schnittstelle (1 Eingang, 2 Ausgänge), z. B. für TTL-UART oder adressierbare LED-Streifen, dazu I2C-Anschluss für einen Temperatur-/Feuchtesensor."
    #define HW_INFO_URL "https://go.openknx.de/up1-gw-uart"
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 6
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 7
    #define SAVE_INTERRUPT_PIN 5
    #define HW_PORT_COUNT 2
    #define HW_PORT_1_GPIO 20
    #define HW_PORT_1_LABEL "Tx"
    #define HW_PORT_2_GPIO 28
    #define HW_PORT_2_LABEL "Out"
    #define I2C_SCL_PIN 17
    #define I2C_SDA_PIN 16
    #define I2C_WIRE Wire
    #define OKNXHW_UP1_CONTROLLER2040
    #define UART1_RX_PIN (21)
    #define UART1_TX_PIN (20)
    #define UART2_TX_PIN (28)
    #define VISO_SENSE_PIN (26)
#endif
