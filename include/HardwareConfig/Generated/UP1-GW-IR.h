#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_UP1_GW_IR
    #define DEVICE_HW_ID 0x1224
    #define DEVICE_ID "UP1-GW-IR"
    #define DEVICE_NAME "OpenKNX UP1 Infrared Gateway"
    #define HW_INFO_TEXT "Infrarot-Gateway auf Basis des OpenKNX UP1 (KNX-TP): sendet und empfängt IR-Signale."
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 6
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 7
    #define SAVE_INTERRUPT_PIN 5
    #define IR_PIN_REC (13)
    #define IR_PIN_SEND (2)
    #define OKNXHW_UP1_APP_IR
    #define OKNXHW_UP1_CONTROLLER2040
#endif
