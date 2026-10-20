#ifndef UI_CORE_H
#define	UI_CORE_H

#include "core.h"

// ui_core: display-agnostic "what to show" computations (resolve_*_field()
// below), pulled out of ui_16x2.c into their own file. This isn't a new
// abstraction layer invented ahead of need -- every one of these functions
// already only touched core.h data (temps[]/config/data/trips) and never
// touched buf/LCD_*/cursor_pos/align, even while it lived in ui_16x2.c.
// Moving it here just makes the file boundary match the dependency shape
// that was already there. print_field()/print_value() (the 16x2-specific
// render half) stay in ui_16x2.c.
//
// Only ui_16x2.c consumes this today. A future renderer (native ssd1322,
// say) would consume the same field_t and place it however fits its own
// display -- pixel coordinates + font instead of cursor_pos/align_t.

// Everything a renderer needs to know about a value except where/how it's
// placed on its own screen.
typedef struct {
    uint24_t value;
    uint8_t frac;
    uint8_t pos_prefix;
    uint8_t pos_suffix;
} field_t;

// frac flags -- any renderer that interprets field_t needs to know both;
// see ui_16x2.c's print_value() for the reference implementation.
//   VALUE_EMPTY:   show a "----"-style placeholder instead of a literal 0.
//   VALUE_TEMP_NA: (temperature only) show temp_sensors_array's "---"
//                  instead of any value -- "no reading", not "reading is
//                  exactly zero", so it's a different flag than
//                  VALUE_EMPTY. Guarded because temp_sensors_array only
//                  exists under TEMPERATURE_SUPPORT.
#define VALUE_EMPTY     0x80
#ifdef TEMPERATURE_SUPPORT
#define VALUE_TEMP_NA   0x40
#endif

#ifdef TEMPERATURE_SUPPORT
// Resolves a core.h sensor index (TEMP_OUT/TEMP_IN/TEMP_ENGINE) into a
// field_t -- DS18B20's fixed-point sign+BCD-ish encoding, "sensor not
// present" (VALUE_TEMP_NA). This is print_temp()'s (ui_16x2_legacy.c /
// the untouched HEADER-mode half of ui_16x2.c's own print_temp()) value
// computation, without the display-placement half.
field_t resolve_temp_field(uint8_t sensor_index, uint8_t show_fract, uint8_t show_plus_sign, uint8_t show_deg_sign);
#endif

field_t resolve_trip_average_speed_field(const print_trip_t *pt);
field_t resolve_trip_average_fuel_field(const print_trip_t *pt);
field_t resolve_trip_odometer_field(const print_trip_t *pt);
field_t resolve_trip_total_fuel_field(const print_trip_t *pt);
field_t resolve_speed_field(uint24_t speed, uint8_t frac, uint8_t pos_prefix);
field_t resolve_taho_field(void);
field_t resolve_fuel_duration_field(void);
field_t resolve_fuel_field(uint24_t fuel, uint8_t fuel_suffix_pos);
field_t resolve_main_odo_field(void);
#ifdef CONTINUOUS_DATA_SUPPORT
field_t resolve_range_field(uint16_t range_km);
#endif

// adc_voltage points at whichever raw ADC reading (adc_voltage.current/
// min/max) the caller wants resolved.
field_t resolve_voltage_field(uint16_t *adc_voltage, uint8_t pos_prefix);

// Acceleration-measurement screen (0-100 etc.). Speed is live-only, 0
// before the car starts moving; time in seconds is shared by the live
// screen and journal playback of a finished run.
field_t resolve_accel_speed_field(void);
field_t resolve_accel_time_field(uint16_t time);

#endif	/* UI_CORE_H */
