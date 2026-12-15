// Copyright 2023 Ethan Perry (@wheres-perry)
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

// Hardware settings for the board. Layout and typing preferences live in
// keymaps/<name>/config.h.

// Double-tap the reset button to enter the RP2040 bootloader (RPI-RP2 drive).
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_TIMEOUT 200U

// TRRS link between the halves.
#define SERIAL_USART_FULL_DUPLEX
#define SERIAL_USART_TX_PIN GP16
#define SERIAL_USART_RX_PIN GP17

// Each half stores whether it is left or right. Set it by flashing with
// -bl uf2-split-left / -bl uf2-split-right (see readme). An EEPROM reset
// (Bootmagic, or a QMK update that changes the EEPROM format) clears it.
#define EE_HANDS

// The half that sees USB traffic becomes master.
#define SPLIT_USB_DETECT
#define SPLIT_USB_TIMEOUT 2000

// With SPLIT_USB_DETECT, a half powered without a host (e.g. a dock with no laptop)
// becomes slave for good. Reboot a slave that never hears from a master so it
// re-runs detection once the host appears.
#define SPLIT_WATCHDOG_ENABLE
