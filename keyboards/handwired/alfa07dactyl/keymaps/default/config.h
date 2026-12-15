/*
Copyright 2012 Jun Wako <wakojun@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#pragma once

// Typing preferences. Board hardware settings are in ../../config.h.

// When the user holds a key after tapping it, the tapping function is repeated by default,
// rather than activating the hold function.
// This allows keeping the ability to auto-repeat the tapping function of a dual-role key.
// QUICK_TAP_TERM enables fine tuning of that ability.
// If set to 0, it will remove the auto-repeat ability and activate the hold function instead.
#define QUICK_TAP_TERM 0
// ...except per key: get_quick_tap_term() in keymap.c re-enables tap-then-hold
// auto-repeat for Backspace.
#define QUICK_TAP_TERM_PER_KEY

// Configure the global tapping term (default: 200ms)
#define TAPPING_TERM 200

// Apply the modifier on keys that are tapped during a short hold of a modtap
#define PERMISSIVE_HOLD

// Home-row mods: a mod-tap followed quickly by a key on the same hand types both
// letters instead of applying the mod. Thumb and Adjust keys are exempt, see
// chordal_hold_layout in keymap.c. Same-hand shortcuts with a home-row mod
// (e.g. Cmd on A + C) need the mod held past TAPPING_TERM.
#define CHORDAL_HOLD

// While typing fast, a mod-tap pressed within this many ms of the previous
// letter is always a tap.
#define FLOW_TAP_TERM 150
