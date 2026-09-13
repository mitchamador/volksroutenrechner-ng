#ifndef UI_H
#define	UI_H

#include "config.h"

// Common UI entry points -- mirrors lcd.h's pattern for
// LCD_SSD1322_1602/LCD_SSD1306_1602/LCD_1602/LCD_1602_I2C: this header
// declares the shared contract unconditionally and conditionally pulls in
// whichever module's own private header is active. main.c/core.c include
// only this file -- never ui_16x2_legacy.h/ui_16x2.h directly -- so neither
// knows or cares which UI module is actually linked in.
//
// Both ui_16x2_legacy.c and ui_16x2.c are always compiled (same as every
// lcd_*.c backend); config.h's UI_16X2_LEGACY define (set only for
// pic16f876a) is what picks which one's body compiles to anything and,
// via the #if below, which private header comes in.

#if defined(UI_16X2_LEGACY)
#include "ui_16x2_legacy.h"
#elif defined(UI_16X2)
#include "ui_16x2.h"
#endif

// Called once per main-loop iteration, from main().
void ui_update(void);

// Copies config.main_param/main_add_param/service_param (packed bitfields,
// not addressable in either module) into that module's own addressable
// params/service_param. Called once from main(), right after core_init() --
// core.c itself never calls this.
void ui_restore_state(void);

// Inverse of ui_restore_state(): packs the module's current
// params/service_param back into config's bitfields so power_off()'s
// save_eeprom() persists them. Called from core.c's power_off() directly,
// not from main(): power_off() disables interrupts, saves everything,
// calls HW_pwr_off(), then spins on while(1) -- it never returns to
// core_tick()/main() on the path where shutdown actually happens, so
// main() has no point at which it could call this itself. This is the one
// unavoidable core.c -> UI-module call.
void ui_save_state(void);

// Displays the service-counter warning on the LCD at startup. The check
// itself (check_service_counters()) is core logic and lives in core.c;
// this half just renders the result. Called from main()'s init sequence.
void print_warning_service_counters(uint8_t warn);

#endif	/* UI_H */
