/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef ZYPEROS_RGB10MAX2_INPUT_H
#define ZYPEROS_RGB10MAX2_INPUT_H

/* The RGB10 Max 2's controls: its device tree's joypad is the R36S's
 * (plastron's board/rgb10max2/dts names it "r36s_Gamepad" on
 * rocknix-singleadc-joypad, with the R36S's vendor, product and version),
 * so it sends the R36S's codes and its table is the R36S's
 * (src/device/r36s_input.h says each). Not read with evtest on a unit yet
 * (docs/devices/rgb10max2.md, "What is tried"). */
#include "r36s_input.h"

#define RGB10MAX2_KEYS       R36S_KEYS
#define RGB10MAX2_STICK_DEAD R36S_STICK_DEAD
#define RGB10MAX2_INPUT      R36S_INPUT
#define RGB10MAX2_SDL_PAD    R36S_SDL_PAD

#endif
