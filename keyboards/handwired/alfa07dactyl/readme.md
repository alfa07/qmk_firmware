# handwired/alfa07dactyl

**This firmware is for the black and yellow keyboard** (RP2040, split, EE_HANDS). The older white and orange keyboard is a different build: don't flash this onto it.

A handwired 5x6 Dactyl-Manuform with 5 thumb keys per side, one RP2040 per half, linked over TRRS (full-duplex serial on GP16/GP17). Based on Ethan Perry's jankrp2040dactyl.

* Keyboard Maintainer: [alfa07](https://github.com/alfa07)
* Hardware Supported: RP2040 boards, one per half
* Pins: see [pin_map.md](pin_map.md)

It works behind a USB dock (CalDigit): `SPLIT_WATCHDOG_ENABLE` in `config.h` lets the halves re-pick the USB side when the laptop connects after the dock already powered the keyboard.

## Build

    qmk compile -kb handwired/alfa07dactyl -km default

## Flash

Each half stores whether it is left or right, so flash each half with its side:

    qmk flash -kb handwired/alfa07dactyl -km default -bl uf2-split-left     # left half
    qmk flash -kb handwired/alfa07dactyl -km default -bl uf2-split-right    # right half

Plug the half straight into the computer, run the command, then enter the bootloader (below). The command waits for the `RPI-RP2` drive and copies the firmware to it.

Always use these split commands after a QMK update or a Bootmagic reset: both clear the stored left/right setting, and both halves then act as the right half. For routine rebuilds a plain copy of `handwired_alfa07dactyl_default.uf2` onto `RPI-RP2` also works.

## Bootloader

Enter the bootloader (the `RPI-RP2` drive appears) in 3 ways:

* **Keycode in layout**: hold the outer bottom key of the half (`` ` `` on the left, `]` on the right; Adjust layer) and tap that half's top outer corner key (`=` on the left, `-` on the right), which is `QK_BOOT`. Only the half plugged into USB resets.
* **Physical reset button**: double-tap reset on the RP2040 board, or hold BOOT while plugging in.
* **Bootmagic reset**: hold the top-left key (left half) or top-right key (right half) while plugging that half in. This also clears EEPROM, including the left/right setting: re-flash that half with its split command afterwards.
