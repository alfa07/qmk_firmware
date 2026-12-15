# AGENTS.md

Personal fork of QMK. The work here is one keyboard: `keyboards/handwired/alfa07dactyl`, the **black and yellow** split Dactyl-Manuform (RP2040 in each half, 5x6 + 5 thumb keys). The owner also has an older **white and orange** keyboard with a different controller and firmware: never build or flash this firmware for it. If it's unclear which keyboard a request is about, ask.

Everything outside `keyboards/handwired/alfa07dactyl/` is upstream QMK. Don't change it. `.github/copilot-instructions.md` is upstream's PR-review guide and doesn't apply to this fork.

## Git

- Branch: `maxim/alfa07dactyl`, kept as upstream QMK `master` plus the keyboard commits on top.
- Remotes: `origin` and `upstream` both point at the official `qmk/qmk_firmware`. **Never push to them.** The owner's fork is the `alfa07` remote, which the branch tracks.
- To update QMK: `git fetch upstream master`, then rebase the keyboard commits onto `upstream/master`, then `git submodule update --init --recursive`. A rebase needs `git push --force-with-lease` to `alfa07`, so ask first.
- Commit subjects: `[Keyboard][alfa07] <what changed>`.

## Files

| File | Holds |
|---|---|
| `keyboard.json` | Matrix pins, layout (`LAYOUT_5x6_5`, 62 keys), split transport, Bootmagic keys, features |
| `config.h` | Board hardware: serial pins, `EE_HANDS`, split USB detect, split watchdog, double-tap reset |
| `keymaps/default/config.h` | Typing preferences: tapping term, quick tap, permissive hold, Chordal Hold, Flow Tap |
| `keymaps/default/rules.mk` | Keymap features (`DYNAMIC_TAPPING_TERM_ENABLE`) |
| `keymaps/default/keymap.c` | Layers `_QWERTY`, `_SYMBOL`, `_ADJUST`; `chordal_hold_layout`; `get_quick_tap_term` |
| `readme.md`, `pin_map.md` | Owner-facing docs: keep them in step with the files above |

Keep hardware settings in the keyboard `config.h` and preferences in the keymap's `config.h`.

## Build and check

    qmk compile -kb handwired/alfa07dactyl -km default
    qmk lint -kb handwired/alfa07dactyl -km default

The newer `keyboard.json` schema is strict. One invalid field (for example `"url": ""`) makes QMK ignore the whole file, and the errors that follow (no layouts, no bootloader) are misleading. Settings QMK has removed or renamed compile silently and do nothing. To confirm a feature really made it in, look for its symbols in the firmware:

    arm-none-eabi-nm -C .build/handwired_alfa07dactyl_default.elf | grep -i <feature>

## Flashing (hardware: needs the owner)

Each half stores whether it's left or right (`EE_HANDS`). Flash each half with its side built in:

    qmk flash -kb handwired/alfa07dactyl -km default -bl uf2-split-left     # left half
    qmk flash -kb handwired/alfa07dactyl -km default -bl uf2-split-right    # right half

The command builds, then waits for the `RPI-RP2` drive. The owner must:

1. Plug **that half** straight into the laptop, not the dock. Left firmware on the right half (or the reverse) makes it act as the wrong half.
2. Enter the bootloader: hold the half's outer bottom key (`` ` `` left, `]` right; the Adjust layer) and tap its top outer corner key (`=` left, `-` right; `QK_BOOT`). Fallbacks: double-tap the RP2040 reset button, hold BOOT while plugging in, or Bootmagic (top-left key on the left half, top-right on the right while plugging in).

Rules:

- Use the split commands after **any QMK update** (when the EEPROM format changes, the first boot erases it) and after **any Bootmagic reset**. Both erase the left/right setting, and then both halves act as the right half.
- Flash **both** halves to the same QMK version. Mixed versions over TRRS misbehave.
- Connect or disconnect the TRRS cable only while USB is unplugged.
- The bootloader shows up on USB as "RP2 Boot" (2e8a:0003); the running keyboard is `rp2040dactyl` (6f75:6900). If a device looks different, stop and ask.
- A prior working `.uf2` copied onto `RPI-RP2` is the rollback.

## Things not to undo

- **Dock fix:** the keyboard is used through a CalDigit USB-C dock. With `SPLIT_USB_DETECT`, a half powered by the dock before a laptop connects makes itself secondary, and the keyboard stays dead until it's replugged. `SPLIT_WATCHDOG_ENABLE` in `config.h` fixes this; keep it.
- **Backspace repeat:** `QUICK_TAP_TERM 0` plus `get_quick_tap_term()` returning `TAPPING_TERM` for `LT1_BS`. Tap Backspace, then hold it, and it repeats.
- **`chordal_hold_layout`:** must list all 62 keys in `LAYOUT_5x6_5` order. Thumb keys and both Adjust keys are `'*'`, so thumb mods and the reset combo work with same-hand keys. Update it whenever the layout changes.
- Keep the ASCII-art comment above each layer in step with its keys.

## After flashing, ask the owner to check

- Each half types its own letters, alone and with the TRRS cable connected.
- Rolls across hands, and the home-row mods (Chordal Hold, Flow Tap 150 ms).
- Backspace tap-then-hold repeat; `DT_UP`, `DT_DOWN`, `DT_PRNT` on the Adjust layer.
- On the dock: disconnect the laptop, wait about 10 seconds, reconnect. The keyboard must type again without being replugged.

## macOS toolchain notes

- Homebrew distrusts the `osx-cross/avr` tap, so its automatic cleanup can delete libraries other toolchains depend on (this once removed `isl` and `libmpc` from `avr-gcc`). Install with `HOMEBREW_NO_AUTOREMOVE=1 HOMEBREW_NO_INSTALL_CLEANUP=1`.
- The RP2040 build uses Homebrew's `arm-none-eabi-gcc` and the Homebrew `qmk` CLI.
