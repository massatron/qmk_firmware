#pragma once

#define SERIAL_USART_HALF_DUPLEX
#define SERIAL_USART_TX_PIN GP1
#define EE_HANDS
#define SPLIT_WATCHDOG_TIMEOUT 300000
#define UNICODE_SELECTED_MODES UNICODE_MODE_LINUX, UNICODE_MODE_WINCOMPOSE

// Double-tap the physical reset button (RUN pin) to enter the UF2 bootloader
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_TIMEOUT 500U

// Bootmagic on the right half: hold Right Ctrl while plugging in USB
#define BOOTMAGIC_ROW_RIGHT 7
#define BOOTMAGIC_COLUMN_RIGHT 0
