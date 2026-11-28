#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_UP1_GW_2XUART
    #define DEVICE_HW_ID 0x1222
    #define DEVICE_ID "UP1-GW-2xUART"
    #define DEVICE_NAME "OpenKNX UP1 UART Gateway"
    #define HW_INFO_TEXT "KNX-TP-Unterputzgerät (UP1-Controller2040) mit zwei UART-Schnittstellen (je RX/TX) und I2C-Anschluss."
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 6
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 7
    #define SAVE_INTERRUPT_PIN 5
    #define I2C_SCL_PIN 17
    #define I2C_SDA_PIN 16
    #define I2C_WIRE Wire
    #define OKNXHW_UP1_CONTROLLER2040
    #define UART1_RX_PIN (21)
    #define UART1_TX_PIN (20)
    #define UART2_RX_PIN (29)
    #define UART2_TX_PIN (28)
#endif
