#ifndef UI_16X2_LEGACY_H
#define	UI_16X2_LEGACY_H

// Legacy 16x2 UI module: menus, screens, editors, and the whole size-optimized
// print_*/lcd_print_* family originally written for the pic16f876a. This is a
// straight extraction of the old main.c screen code -- content is unchanged,
// only the file boundary is new. Do not "clean up" definitions here without
// checking every #ifdef target still compiles, especially pic16f876a.
//
// Public surface used from outside this module -- generic names, mirroring
// the LCD_* backend convention (lcd_hd44780.c/lcd_ssd1306.c/lcd_ssd1322.c
// all implement the same LCD_* entry points; whichever .c file is in
// build/Makefile's SRCS wins). Swapping in a different UI module means
// implementing these same 3 names in a different .c file -- main.c and
// core.c don't need to change:
//   - ui_update()             called once per main-loop iteration, from main()
//   - ui_restore_state()      called once from main(), right after core_init()
//   - ui_save_state()         called from core.c's power_off() -- see the
//                             comment on ui_save_state() below for why this
//                             one can't move to main() like ui_restore_state did
//   - print_warning_service_counters()     called from main()'s init sequence
//                             (module-specific, not part of the generic
//                             contract above)

#include "core.h"

typedef union {
    uint8_t byte;
    struct {
        unsigned trip : 4;
        unsigned config_switch : 1;
        unsigned skip_key_handler : 1;
        unsigned drive_mode : 1;
        unsigned dummy : 1;
    };
} main_page_t;

typedef struct {
    void (*screen)(void);
    main_page_t page;
} screen_item_t;

typedef struct {
    const char *title;
    uint8_t index;
} config_page_t;

typedef struct {
    void (*screen)(void);
    config_page_t page;
} screen_config_item_t;

// TEMP_NONE/TEMP_OUT/TEMP_IN/TEMP_ENGINE/TEMP_CONFIG (indices into core's
// temps[] array) live in core.h now -- they identify a physical sensor
// slot, not a presentation choice. Only the print_temp() formatting flags
// below are this module's concern.
#define PRINT_TEMP_PARAM_HEADER       0x80
#define PRINT_TEMP_PARAM_FRACT        0x40
#define PRINT_TEMP_PARAM_NO_PLUS_SIGN 0x20
#define PRINT_TEMP_PARAM_DEG_SIGN     0x10
#define PRINT_TEMP_PARAM_MASK         0x0F

typedef struct {
    uint8_t *p;         // value pointer
    uint8_t min;        // min value
    uint8_t max;        // max value
    uint8_t pos;        // cursor position
} time_editor_item_t;

// UI navigation state (which sub-page/parameter is currently shown). params
// and service_param are private to this module (static in ui_16x2_legacy.c)
// -- not exported. main/main_add/service_param exist only because they need
// to be addressable (config.main_param/main_add_param/service_param are
// :4 bitfields in a packed union, and select_param()/handle_keys_next_prev()
// need a plain uint8_t*); tmp is pure UI scratch with no persisted
// counterpart. See ui_restore_state()/ui_save_state() below for how the
// addressable copies are synced with the persisted bitfields.
typedef struct {
    uint8_t main;
    uint8_t main_add;
    uint8_t tmp;        // cleared on screen item change, used also as additional page index
} params_t;

// Called once per main-loop iteration from main(). Contains the menu
// navigation/dispatch/refresh-timing logic that used to be the tail half of
// main()'s while(1) body.
void ui_update(void);

// Copies config.main_param/main_add_param/service_param (packed bitfields,
// not addressable) into this module's own addressable params/service_param.
// Called once from main(), right after core_init() -- core.c itself no
// longer knows this function exists. The old set_params() (deleted) used to
// bundle this together with set_consts() and had two call sites: power_on()
// (startup -- nothing after it depended on UI state, so moving the restore
// here is behaviorally identical, just relocated) and a config-mode-exit
// handler in this file (which only ever needed set_consts() -- exiting the
// config menu never touches main_param/main_add_param/service_param, so
// that call site now calls set_consts() directly and no longer needs this
// function at all).
void ui_restore_state(void);

// Inverse of ui_restore_state(): copies this module's current
// params/service_param back into config.main_param/main_add_param/
// service_param so power_off()'s save_eeprom() persists them.
//
// Unlike ui_restore_state(), this one is still called from core.c's
// power_off() directly, not from main(): power_off() disables interrupts,
// saves everything, calls HW_pwr_off(), then spins on while(1) -- it never
// returns to core_tick()/main() on the path where shutdown actually
// happens, so main() has no point at which it could call this itself.
// core.c calling into "whichever UI module is linked in" here is
// unavoidable without restructuring power_off() to not be terminal, which
// isn't worth the risk for this refactor.
void ui_save_state(void);

// Displays the service-counter warning on the LCD at startup. The check
// itself (check_service_counters()) is core logic and lives in core.c;
// this half just renders the result.
void print_warning_service_counters(uint8_t warn);

#endif	/* UI_16X2_LEGACY_H */
