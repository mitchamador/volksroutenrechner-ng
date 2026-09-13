#ifndef UI_16X2_H
#define	UI_16X2_H

// 16x2 UI module: menus, screens, editors -- behaviorally identical to
// ui_16x2_legacy.c/.h, but without that module's pic16f876a-driven
// byte-economy tricks (packed POS_COMPOSE args, buf's tail used as scratch,
// dead #if 1/#else alternates). ui_16x2_legacy.c/.h are frozen (still built
// for pic16f876a, which needs every one of those tricks to fit). Both this
// file and ui_16x2_legacy.c are always compiled; config.h's UI_16X2_LEGACY
// define (set only for pic16f876a) picks which one's body actually compiles
// to anything -- see ui.h. Screen/editor logic below is an unmodified copy
// of ui_16x2_legacy.c/.h as of this file's creation -- only the
// print_*/lcd_print_* foundation changed. If you fix a bug here, check
// whether ui_16x2_legacy.c needs the same fix (and vice versa) -- the two
// files are not kept in sync automatically.
//
// This module's private declarations only -- the public entry points
// (ui_update()/ui_restore_state()/ui_save_state()/
// print_warning_service_counters()) are declared once, unconditionally, in
// ui.h, which main.c/core.c include instead of this file.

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
// and service_param are private to this module (static in ui_16x2.c)
// -- not exported. main/main_add/service_param exist only because they need
// to be addressable (config.main_param/main_add_param/service_param are
// :4 bitfields in a packed union, and select_param()/handle_keys_next_prev()
// need a plain uint8_t*); tmp is pure UI scratch with no persisted
// counterpart. See ui.h for ui_restore_state()/ui_save_state(), which sync
// the addressable copies with the persisted bitfields.
typedef struct {
    uint8_t main;
    uint8_t main_add;
    uint8_t tmp;        // cleared on screen item change, used also as additional page index
} params_t;

#endif	/* UI_16X2_H */

