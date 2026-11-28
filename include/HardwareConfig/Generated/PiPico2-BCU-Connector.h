#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_PIPICO2_BCU_CONNECTOR
    #define DEVICE_HW_ID 0x1F01
    #define DEVICE_ID "PiPico2-BCU-Connector"
    #define DEVICE_NAME "OpenKNX PiPico2 BCU Connector"
    #define HW_INFO_TEXT "Adapterplatine, die einen Raspberry Pi Pico 2 (RP2350) mit einer NanoBCU oder MicroBCU verbindet: KNX-Anschluss (TP), Reset- und Prog-Taster, Prog-LED."
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 21
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 22
    #define SAVE_INTERRUPT_PIN 20
#endif
