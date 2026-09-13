#include "core.h"
#include "ui.h"

// Entry point. Everything that used to live in this file's giant main()
// has moved out:
//   - core.c     HW/EEPROM/power/sensor logic (core_init/core_tick and
//                everything they call)
//   - a UI module (ui_16x2_legacy.c for pic16f876a, ui_16x2.c otherwise --
//                see ui.h/config.h's UI_16X2_LEGACY) implementing
//                ui_update()/ui_restore_state()/ui_save_state() and
//                everything they call
//
// main() itself is now just: start up, restore UI state, then repeatedly
// tick the core and update the UI -- the Arduino setup()/loop() shape. This
// file includes only ui.h -- never ui_16x2_legacy.h/ui_16x2.h directly --
// so it doesn't know or care which UI module is actually linked in.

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
