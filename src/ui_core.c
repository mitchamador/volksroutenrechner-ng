#include "ui_core.h"
#include "locale.h"
#include "ds18b20.h"

#if !defined(UI_16X2_LEGACY)

#ifdef TEMPERATURE_SUPPORT
field_t resolve_temp_field(uint8_t sensor_index, uint8_t show_fract, uint8_t show_plus_sign, uint8_t show_deg_sign) {
    uint16_t t = temps[sensor_index];
    uint8_t pos_suffix = show_deg_sign ? POS_CELS : POS_NONE;

    if (t == DS18B20_TEMP_NONE) {
        return (field_t) { .value = 0, .frac = VALUE_TEMP_NA, .pos_prefix = POS_NONE, .pos_suffix = pos_suffix };
    }

    uint8_t sign = POS_NONE;
    if (t & 0x8000) {
        t = (~t) + 1;
        sign = POS_MINUS;
    } else if (show_plus_sign) {
        sign = POS_PLUS;
    }

    t = (uint16_t) ((t >> 4) * 10 + (((t & 0x000F) * 10) >> 4));

    uint8_t frac = 0;
#if defined(TEMPERATURE_FRACTIONAL)
    if (show_fract) {
        frac = 1;
    } else {
        t /= 10;
    }
#else
    t /= 10;
#endif

    return (field_t) { .value = t, .frac = frac, .pos_prefix = sign, .pos_suffix = pos_suffix };
}
#endif

// print trip average speed
field_t resolve_trip_average_speed_field(const print_trip_t *pt) {
    return (field_t) { .value = pt->average_speed, .frac = VALUE_EMPTY | 1, .pos_prefix = POS_NONE, .pos_suffix = POS_KMH };
}

// print trip average fuel
field_t resolve_trip_average_fuel_field(const print_trip_t *pt) {
    return (field_t) { .value = pt->average_fuel, .frac = VALUE_EMPTY | 1, .pos_prefix = POS_NONE, .pos_suffix = POS_LKM };
}

// print trip odometer
field_t resolve_trip_odometer_field(const print_trip_t *pt) {
    return (field_t) { .value = pt->odo, .frac = 1, .pos_prefix = POS_NONE, .pos_suffix = POS_KM };
}

// print trip total fuel
field_t resolve_trip_total_fuel_field(const print_trip_t *pt) {
    return (field_t) { .value = pt->fuel, .frac = 1, .pos_prefix = POS_NONE, .pos_suffix = POS_LITR };
}

// print speed
field_t resolve_speed_field(uint24_t speed, uint8_t frac, uint8_t pos_prefix) {
    return (field_t) { .value = speed, .frac = frac, .pos_prefix = pos_prefix, .pos_suffix = POS_KMH };
}

// print taho
field_t resolve_taho_field(void) {
    return (field_t) { .value = data.taho_rpm, .frac = VALUE_EMPTY | 0, .pos_prefix = POS_NONE, .pos_suffix = POS_OMIN };
}

// print fuel duration
field_t resolve_fuel_duration_field(void) {
    return (field_t) { .value = data.fuel_duration_ms, .frac = 2, .pos_prefix = POS_NONE, .pos_suffix = POS_MS };
}

// print fuel consumption (l/h or l/100km)
field_t resolve_fuel_field(uint24_t fuel, uint8_t fuel_suffix_pos) {
    return (field_t) { .value = fuel, .frac = 1, .pos_prefix = POS_NONE, .pos_suffix = fuel_suffix_pos };
}

// print main odometer
field_t resolve_main_odo_field(void) {
    return (field_t) { .value = (uint24_t) config.odo, .frac = 0, .pos_prefix = POS_NONE, .pos_suffix = POS_KM };
}

#ifdef CONTINUOUS_DATA_SUPPORT
// Remaining range, rounded to 10 km: data.range_km shifts by a few km every
// time the fuel figure or the filter updates, and the last digit would just
// flicker. Rounding is a display concern, so data.range_km itself stays exact.
// Capped so a degenerate value (avg -> 0 gives 0xFFFF) still fits the cell,
// and so the +5 below can't overflow 16 bits.
field_t resolve_range_field(uint16_t range_km) {
    if (range_km > 9990) {
        range_km = 9990;
    }
    return (field_t) { .value = (uint24_t) ((range_km + 5) / 10 * 10), .frac = VALUE_EMPTY | 0, .pos_prefix = POS_NONE, .pos_suffix = POS_KM };
}
#endif

// Resolves a raw ADC voltage reading (current/min/max -- whichever pointer
// is passed) into a field_t. get_voltage_value() is core.c's own ADC->volts
// conversion; this just packages the result with the fixed formatting
// (1 fractional digit, POS_VOLT suffix) print_voltage() used to apply.
field_t resolve_voltage_field(uint16_t *adc_voltage, uint8_t pos_prefix) {
    return (field_t) { .value = get_voltage_value(adc_voltage), .frac = 1, .pos_prefix = pos_prefix, .pos_suffix = POS_VOLT };
}

// Live speed during an acceleration measurement (0 before the car starts
// moving -- accel_meas_drive_fl is unset). Only used live; the journal
// playback of a finished run shows "lower-upper" instead, which isn't a
// field_t (see resolve_accel_time_field for the part of that screen that
// is).
field_t resolve_accel_speed_field(void) {
    uint16_t speed = accel_meas_drive_fl != 0
        ? (uint16_t) ((360000UL * HW_SPEED_TIMER_TICKS_PER_PERIOD / config.odo_const) / accel_meas_speed)
        : 0;
    return (field_t) { .value = speed, .frac = 0, .pos_prefix = POS_NONE, .pos_suffix = POS_KMH };
}

// Elapsed time for an acceleration measurement, in seconds -- shared by
// the live screen (accel_meas_timer) and journal playback of a finished
// run (accel_item->time), both of which pass their own uint16_t in.
field_t resolve_accel_time_field(uint16_t time) {
    return (field_t) { .value = time, .frac = 2, .pos_prefix = POS_NONE, .pos_suffix = POS_SEC };
}

#endif