#pragma once
/**
 * Shelly Hardware definition header file
 *
 * File: Shelly.h
 * Hardware: Other
 * Responsible: andrewagner86
 *
 * Identity of the Shelly devices with OpenKNX firmware (application OAM-Shelly, KNX-IP over WiFi).
 * The pins and functions are defined in include/hardware.h of OAM-Shelly, which includes this file
 * and defines DEVICE_ID and DEVICE_NAME identically.
 *
 * More info about the Hardware visit: https://github.com/OpenKNX/OAM-Shelly
 *
 * ATTENTION:
 *    Do not include this file directly.
 *    It will be included by the HardwareConfig.h file.
 */

#pragma region "Shelly"

#ifdef DEVICE_SHELLY_PLUG_S_GEN3
    // Shelly Plug S MTR Gen3: plug, ESP32-C3, 1 relay, power metering (BL0942), button, RGB LED ring
    #define DEVICE_ID "SHELLY-PLUG-S-GEN3"
    #define DEVICE_NAME "Shelly Plug S MTR Gen3"
    #define DEVICE_NO 0x2511
#endif

#pragma endregion
