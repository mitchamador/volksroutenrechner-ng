#include "core.h"
#include "ui_16x2_legacy.h"

// Entry point. Everything that used to live in this file's giant main()
// has moved out:
//   - core.c            HW/EEPROM/power/sensor logic (core_init/core_tick
//                        and everything they call)
//   - ui_16x2_legacy.c   16x2 menu navigation, screens, editors
//                        (ui_update()/ui_restore_state() and everything
//                        they call)
//
// main() itself is now just: start up, restore UI state, then repeatedly
// tick the core and update the UI -- the Arduino setup()/loop() shape.
// ui_update()/ui_restore_state()/ui_save_state() are generic entry-point
// names (mirroring LCD_*): swapping in a different UI module only means
// changing which .c file build/Makefile compiles -- this file and core.c
// don't need to change.

void main(void) {
    core_init();

    // core_init()/power_on() no longer touch UI state at all -- restore it
    // here, once, now that core is fully initialized. Nothing power_on()
    // does depends on it, so this is a pure relocation, not a behavior
    // change.
    ui_restore_state();

#ifdef SERVICE_COUNTERS_CHECKS_SUPPORT
    if (config.settings.service_alarm) {
        uint8_t warn = check_service_counters();
        print_warning_service_counters(warn);
    }
#endif

    // wait for the first ADC conversion before doing anything else
    while (adc_voltage.current == 0 && screen_refresh == 0)
        ;

    // force an initial fill_live_data()/fill_misc_values() pass
    screen_refresh = 1;

    for (;;) {
        core_tick();
        ui_update();
    }
}
