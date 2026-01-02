#pragma once
/*
        "handedness": {
            "matrix_grid": ["F7", "D4"]
        },
        "usb_detect": {
            "enabled": true
        },

*/


#define TAP_CODE_DELAY 5
//#define EE_HANDS
#define MASTER_RIGHT

#define BOTH_SHIFTS_TURNS_ON_CAPS_WORD
//#define POINTING_DEVICE_AUTO_MOUSE_ENABLE
//#define AUTO_MOUSE_DEFAULT_LAYER 1

#define PMW33XX_CS_PIN B6
#define PMW33XX_CPI 900 //1600 is default
#define ROTATIONAL_TRANSFORM_ANGLE -90
#define POINTING_DEVICE_INVERT_X

#define MATRIX_ROWS         (4 * 2)  // split keyboard
#define MATRIX_COLS         6
#define MATRIX_MASKED

// To squeeze firmware size
#undef LOCKING_SUPPORT_ENABLE
#undef LOCKING_RESYNC_ENABLE
