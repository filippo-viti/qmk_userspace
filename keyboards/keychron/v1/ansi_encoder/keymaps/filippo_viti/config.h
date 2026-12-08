#pragma once

/* Ensure distinct USB HID frames between Compose key, accent, and vowel on Linux Wayland */
#define TAP_CODE_DELAY 10

/* Default LED state: neutral solid white (0 hue, 6 x RGB_MATRIX_SAT_STEP(16) = 96 sat) */
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_SOLID_COLOR
#define RGB_MATRIX_DEFAULT_HUE  0
#define RGB_MATRIX_DEFAULT_SAT  96
