#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_DEV_REG1_LAN_TP_Base_V00_02
    #define DEVICE_HW_ID 0x10F0
    #define DEVICE_ID "REG1-DEV-LAN-TP-Base-V00-02"
    #define DEVICE_NAME "OpenKNX REG1 Basismodul LAN+TP Devboard V00.02"
    #define HW_INFO_TEXT "Entwicklungsplatine V00.02 des REG1 Basismodul LAN+TP: ControllerESP V00.02 (ESP32) mit Ethernet-PHY LAN8720 (RMII) und KNX-TP, Front-Platine RGB."
    #define KNX_UART_NUM 1
    #define KNX_UART_RX_PIN 37
    #define KNX_UART_TX_PIN 14
    #define PROG_LED_PIN 0
    #define PROG_LED_COLOR OpenKNX::Led::Color::Red
    #define PROG_BUTTON_PIN 39
    #define SAVE_INTERRUPT_PIN 36
    #define INFO1_LED_PIN 1
    #define INFO1_LED_COLOR OpenKNX::Led::Color::Green
    #define INFO2_LED_PIN 2
    #define INFO2_LED_COLOR OpenKNX::Led::Color::Green
    #define INFO3_LED_PIN 3
    #define INFO3_LED_COLOR OpenKNX::Led::Color::Green
    #define ETH_PHY_TYPE ETH_PHY_LAN8720
    #define ETH_PHY_ADDR 0
    #define ETH_PHY_MDC 33
    #define ETH_PHY_MDIO 32
    #define ETH_PHY_POWER 2
    #define ETH_CLK_MODE ETH_CLOCK_GPIO0_IN
    #define FUNC1_BUTTON_PIN 38
    #define FUNC2_BUTTON_PIN 34
    #define FUNC3_BUTTON_PIN 35
    #define OPENKNX_SERIALLED_ENABLE
    #define OPENKNX_SERIALLED_PIN 4
    #define OPENKNX_SERIALLED_NUM 4
    #define OPENKNX_LEDCOLOR_CALIBRATION {50, 35, 63}
    #define OPENKNX_LEDEFFECT_PULSE_MIN 50
    #define OKNXHW_REG1_CONTROLLERESP_V00_02
    #define OKNXHW_REG1_FRONT_RGB
    #define REG1_APP_PIN1 (12)
    #define REG1_APP_PIN2 (15)
    #define REG1_APP_PIN3 (13)
    #define REG1_APP_PIN4 (5)
    #define REG1_APP_PIN5 (8)
    #define REG1_APP_PIN6 (7)
    #define REG1_APP_PIN7 (17)
    #define REG1_FRONT_PIN10 (39)
    #define REG1_FRONT_PIN3 (38)
    #define REG1_FRONT_PIN4 (34)
    #define REG1_FRONT_PIN7 (35)
    #define REG1_FRONT_PIN8 (4)
#endif
