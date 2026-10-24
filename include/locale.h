#ifndef LOCALE_H
#define	LOCALE_H

#include "version.h"
#include "utils.h"

// The PROGMEM const char ...[] = ...; definitions used to live here
// directly in this header. That's fine as long as exactly one .c file
// ever #includes locale.h -- which stopped being true once the old
// main.c was split into core.c/ui_16x2_legacy.c/main.c. Now more than
// one translation unit includes this header, so each PROGMEM array got
// its own copy -- "multiple definition of ..." at link time. The real
// definitions now live in locale.c (compiled once); this header only
// declares them extern, which every includer is allowed to do.

typedef enum {
    POS_KMH=1,        
    POS_OMIN,        
    POS_LKM,        
    POS_LH,        
    POS_HOUR,        
    POS_LITR,        
    POS_VOLT,        
    POS_KM,        
    POS_SEC,        
    POS_CELS,        
    POS_MIN,
    POS_MAX,        
    POS_MS,        
#if defined(CONTINUOUS_DATA_SUPPORT)
    POS_RANGE,
#endif
#if !defined(UI_16X2_LEGACY)
    // POS_PLUS/POS_MINUS pull 2 extra symbols_array entries into every
    // build that includes this header -- ui_16x2_legacy.c (pic16f876a)
    // never uses them (its own print_temp() writes '+'/'-' directly, not
    // through this table), and pic16f876a has no flash to spare, so they
    // (and POS_NONE, kept last so it's easy to add more guarded entries
    // above it without renumbering) are excluded from that build entirely.
    POS_PLUS,
    POS_MINUS,
#endif
    POS_NONE
} symbols_t;

typedef enum {
    TRIPS_POS_CURR=1,
    TRIPS_POS_DAY,
    TRIPS_POS_A,
    TRIPS_POS_B,
} trips_name_t;

#define EMPTY                           "----"
#define NO_TIME                         "-----'--"

#define ACCEL_MEAS_ARRAY                "\0 0-100\0 0-60\0 60-100\0 80-120"

#if !defined(LOCALE_RUSSIAN)

// 1602 english locale

#define TRIPS_ARRAY                     "\0cur\0day\0A\0B"

#define TRIP                            "trip "

#define ON_OFF_ARRAY                    "\0 off\0  on"

#define TIME_CORRECTION                 "time correction?"

#define RESET_DATA                      "reset?"

#define VOLTAGE                         "voltage"

#define CONTINUOUS_DATA                 "remains"

#define ACCEL_MEAS_TIMING               "timing"

#define ACCEL_MEAS_SIMPLE               "0-100 timing"

#define ACCEL_MEAS_WAIT                 "wait for start"

#define TIMEOUT                         "timeout" 

#define WARNING                         "warning"

#define CONFIG_MENU_TITLE               "config menu"

#define SERVICE_COUNTERS_ARRAY          "\0engine hours\0engine oil\0gearbox oil\0air filter\0spark plugs"

#define SETTING_PAIRPAR_INJ             "\0pair/par inj"

#ifdef INSTANT_FUEL_AVERAGE_SUPPORT
#define SETTING_INSTANT_FUEL_AVERAGE    "\0inst. avg"
#endif

#ifdef JOURNAL_SUPPORT
#define SETTING_TRIPB_MONTH             "\0trip B month"
#endif

#ifndef SIMPLE_TRIPC_TIME_CHECK
#define SETTING_TRIPC_DAY               "\0trip C day"
#endif

#ifdef TEMPERATURE_SUPPORT
#define SETTING_INOUT_TEMP              "\0in/out temp"
#endif

#ifdef DS3231_TEMP
#define SETTING_DS3231_TEMP             "\0ds3231 temp"
#endif

#ifdef SERVICE_COUNTERS_CHECKS_SUPPORT
#define SETTING_SERVICE_ALARM           "\0serv alarm"
#endif

#ifdef SOUND_SUPPORT
#define SETTING_KEY_SOUND               "\0key sound"
#endif

#ifdef FUEL_TANK_SUPPORT
#define SETTING_ADC_FUEL_NORMALIZE      "\0adc fuel nor"
#endif

#if defined(LCD_1602) && defined(LCD_1602_I2C)
#define SETTING_LCD_1602_I2C            "\0001602 i2c"
#endif

#ifdef ADC_BUTTONS_SUPPORT
#define SETTING_ADC_BUTTONS             "\0adc buttons"
#endif

#ifdef ENCODER_SUPPORT
#define SETTING_ENCODER                 "\0encoder"
#endif

#define TEMP_SENSORS_ARRAY              "\0---\0out\0in\0 eng\0"

#define TEMP_NO_SENSORS                 "no sensors found"

#define JOURNAL_VIEWER                  "journal viewer"

#define JOURNAL_VIEWER_ITEMS_ARRAY      "\0current trip\0trip A\0trip B\0accel logger"

#define JOURNAL_VIEWER_NO_ITEMS         "no items"

#define CONFIG_MENU_FUEL_CONSTANT       "fuel constant"

#define CONFIG_MENU_VSS_CONSTANT        "vss constant"

#define CONFIG_MENU_TOTAL_TRIP          "total trip"

#define CONFIG_MENU_VOLTAGE_ADJUST      "voltage adjust"

#define CONFIG_MENU_SETTINGS_BITS       "settings bits"

#if defined(MIN_SPEED_CONFIG)
#define CONFIG_MENU_MIN_SPEED           "min speed"
#endif

#if defined(LCD_CONTRAST_CONFIG)
#define CONFIG_MENU_LCD_CONTRAST        "lcd contrast"
#endif

#if defined(FUEL_TANK_CONFIG)
#define CONFIG_MENU_FUEL_TANK           "fuel tank"
#endif

#if defined(DS18B20_CONFIG)
#define CONFIG_MENU_TEMP_SENSORS        "temp sensors"
#endif

#if defined(SERVICE_COUNTERS_CHECKS_SUPPORT)
#define CONFIG_MENU_SERVICE_COUNTERS    "service cntrs"
#endif

#define CONFIG_MENU_VERSION_INFO        "sw version"

#define DAY_OF_WEEK_ARRAY               "\0monday\0tuesday\0wednesday\0thursday\0friday\0saturday\0sunday"

#define MONTH_ARRAY                     "\0jan\0feb\0mar\0apr\0may\0jun\0jul\0aug\0sep\0oct\0nov\0dec"

#define TEMP_SENSOR                     "t.sensor"

#else /* LOCALE_RUSSIAN */

#if (defined(LCD_SSD1306_1602) || defined(LCD_SSD1322_1602))
#error("LOCALE_RUSSIAN is not supported on this display -- font has no Cyrillic glyphs")
#endif

// 1602 russian locale

// " тек дн А Б"
#define TRIPS_ARRAY                     "\0\xBF\x65\xBA\0\xE3\xBD\0A\0B"

// "проб "
#define TRIP                            "\xBE\x70\x6F\xB2. "

// "выкл  вкл"
#define ON_OFF_ARRAY                    "\0\xB3\xC3\xBA\xBB\0 \xB3\xBA\xBB"

// "корр. времени?"
#define TIME_CORRECTION                 "\xBA\x6F\x70\x70. \xB3\x70\x65\xBC\x65\xBD\xB8?"

// "сброс?"
#define RESET_DATA                      "\x63\xB2\x70\x6F\x63?"

// "напряж."
#define VOLTAGE                         "\xBD\x61\xBE\x70\xC7\xB6."

// "остаток"
#define CONTINUOUS_DATA                 "\x6F\x63\xBF\x61\xBF\x6F\xBA"

// "разгон"
#define ACCEL_MEAS_TIMING               "\x70\x61\xB7\xB4\x6F\xBD"

// "разгон 0-100"
#define ACCEL_MEAS_SIMPLE               "\x70\x61\xB7\xB4\x6F\xBD 0-100"

// "ожид. старта"
#define ACCEL_MEAS_WAIT                 "\x6F\xB6\xB8\xE3. \x63\xBF\x61\x70\xBF\x61"

// "таймаут"
#define TIMEOUT                         "\xBF\x61\xB9\xBC\x61\x79\xBF" 

// "внимание"
#define WARNING                         "\xB3\xBD\xB8\xBC\x61\xBD\xB8\x65"

// "настройки"
#define CONFIG_MENU_TITLE               "\xBD\x61\x63\xBF\x70\x6F\xB9\xBA\xB8"

// " моточасы масло двиг. масло кпп возд. фильтр свечи"
#define SERVICE_COUNTERS_ARRAY          "\0\xBC\x6F\xBF\x6F\xC0\x61\x63\xC3\0\xBC\x61\x63\xBB\x6F \xE3\xB3\xB8\xB4.\0\xBC\x61\x63\xBB\x6F \xBA\xBE\xBE\0\xB3\x6F\xB7\xE3. \xE4\xB8\xBB\xC4\xBF\x70\0\x63\xB3\x65\xC0\xB8"

// "пар. впрыск"
#define SETTING_PAIRPAR_INJ             "\0\xBE\x61\x70. \xB3\xBE\x70\xC3\x63\xBA"

// "мгн. усредн."
#ifdef INSTANT_FUEL_AVERAGE_SUPPORT
#define SETTING_INSTANT_FUEL_AVERAGE    "\0\xBC\xB4\xBD. \x79\x63\x70\x65\xE3\xBD."
#endif

// "проб. B мес."
#ifdef JOURNAL_SUPPORT
#define SETTING_TRIPB_MONTH             "\0\xBE\x70\x6F\xB2. B \xBC\x65\x63."
#endif

#ifndef SIMPLE_TRIPC_TIME_CHECK
// "проб. C дн."
#define SETTING_TRIPC_DAY               "\0\xBE\x70\x6F\xB2. C \xE3\xBD."
#endif

#ifdef TEMPERATURE_SUPPORT
// "вн/нар темп."
#define SETTING_INOUT_TEMP              "\0\xB3\xBD/\xBD\x61\x70 \xBF\x65\xBC\xBE"
#endif

#ifdef DS3231_TEMP
// "ds3231 темп"
#define SETTING_DS3231_TEMP             "\0ds3231 \xBF\x65\xBC\xBE"
#endif

#ifdef SERVICE_COUNTERS_CHECKS_SUPPORT
// "звук серв."
#define SETTING_SERVICE_ALARM           "\0\xB7\xB3\x79\xBA \x63\x65\x70\xB3."
#endif

#ifdef SOUND_SUPPORT
// "звук кнопок"
#define SETTING_KEY_SOUND               "\0\xB7\xB3\x79\xBA \xBA\xBD\x6F\xBE\x6F\xBA"
#endif

#ifdef FUEL_TANK_SUPPORT
// ""
#define SETTING_ADC_FUEL_NORMALIZE      "\0adc fuel nor"
#endif

#if defined(LCD_1602) && defined(LCD_1602_I2C)
#define SETTING_LCD_1602_I2C            "\0001602 i2c"
#endif

#ifdef ADC_BUTTONS_SUPPORT
// "АЦП кнопки"
#define SETTING_ADC_BUTTONS             "\0\x61\xE5\xBE\x20\xBA\xBD\x6F\xBE\xBA\xB8"
#endif

#ifdef ENCODER_SUPPORT
#define SETTING_ENCODER                 "\0\xC5\xBD\xBA\x6F\xE3\x65\x70"
#endif

// "\0---\0нар\0вн\0  дв\0"
#define TEMP_SENSORS_ARRAY              "\0---\0\xBD\x61\x70\0\xB3\xBD\0  \xE3\xB3\0"

// "датч. не найдены"
#define TEMP_NO_SENSORS                 "\xE3\x61\xBF\xC0. \xBD\x65 \xBD\x61\xB9\xE3\x65\xBD\xC3"

// "просмотр журнала"
#define JOURNAL_VIEWER                  "\xBE\x70\x6F\x63\xBC\x6F\xBF\x70 \xB6\x79\x70\xBD\x61\xBB\x61"

// " текущий проб. проб. A проб. B изм. разгона"
#define JOURNAL_VIEWER_ITEMS_ARRAY      "\0\xBF\x65\xBA\x79\xE6\xB8\xB9 \xBE\x70\x6F\xB2.\0\xBE\x70\x6F\xB2. A\0\xBE\x70\x6F\xB2. B\0\xB8\xB7\xBC. \x70\x61\xB7\xB4\x6F\xBD\x61"

// "нет записей"
#define JOURNAL_VIEWER_NO_ITEMS         "\xBD\x65\xBF \xB7\x61\xBE\xB8\x63\x65\xB9"

// "конст. топл."
#define CONFIG_MENU_FUEL_CONSTANT       "\xBA\x6F\xBD\x63\xBF. \xBF\x6F\xBE\xBB."

// "конст. скор."
#define CONFIG_MENU_VSS_CONSTANT        "\xBA\x6F\xBD\x63\xBF. \x63\xBA\x6F\x70."

// "общий пробег"
#define CONFIG_MENU_TOTAL_TRIP          "\x6F\xB2\xE6\xB8\xB9 \xBE\x70\x6F\xB2\x65\xB4"

// "настр. напряж."
#define CONFIG_MENU_VOLTAGE_ADJUST      "\xBD\x61\x63\xBF\x70. \xBD\x61\xBE\x70\xC7\xB6."

// "биты настроек"
#define CONFIG_MENU_SETTINGS_BITS       "\xB2\xB8\xBF\xC3 \xBD\x61\x63\xBF\x70\x6F\x65\xBA"

#if defined(MIN_SPEED_CONFIG)
// "мин. скорость"
#define CONFIG_MENU_MIN_SPEED           "\xBC\xB8\xBD. \x63\xBA\x6F\x70\x6F\x63\xBF\xC4"
#endif

#if defined(LCD_CONTRAST_CONFIG)
// "lcd контраст"
#define CONFIG_MENU_LCD_CONTRAST        "lcd \xBA\x6F\xBD\xBF\x70\x61\x63\xBF"
#endif

#if defined(FUEL_TANK_CONFIG)
// "бак"
#define CONFIG_MENU_FUEL_TANK           "\xB2\x61\xBA"
#endif


#if defined(DS18B20_CONFIG)
// "темп. датчики"
#define CONFIG_MENU_TEMP_SENSORS        "\xBF\x65\xBC\xBE. \xE3\x61\xBF\xC0\xB8\xBA\xB8"
#endif

#if defined(SERVICE_COUNTERS_CHECKS_SUPPORT)
// "серв. интерв."
#define CONFIG_MENU_SERVICE_COUNTERS    "\x63\x65\x70\xB3. \xB8\xBD\xBF\x65\x70\xB3."
#endif

// "версия по"
#define CONFIG_MENU_VERSION_INFO        "\xB3\x65\x70\x63\xB8\xC7 \xBE\x6F"

// "понедельник вторник среда четверг пятница суббота воскресенье"
#define DAY_OF_WEEK_ARRAY               "\x00\xBE\x6F\xBD\x65\xE3\x65\xBB\xC4\xBD\xB8\xBA\x00\xB3\xBF\x6F\x70\xBD\xB8\xBA\x00\x63\x70\x65\xE3\x61\x00\xC0\x65\xBF\xB3\x65\x70\xB4\x00\xBE\xC7\xBF\xBD\xB8\xE5\x61\x00\x63\x79\xB2\xB2\x6F\xBF\x61\x00\xB3\x6F\x63\xBA\x70\x65\x63\x65\xBD\xC4\x65"

// " янв фев мар апр май июн июл авг сен окт ноя дек"
#define MONTH_ARRAY                     "\x00\xC7\xBD\xB3\x00\xE4\x65\xB3\x00\xBC\x61\x70\x00\x61\xBE\x70\x00\xBC\x61\xB9\x00\xB8\xC6\xBD\x00\xB8\xC6\xBB\x00\x61\xB3\xB4\x00\x63\x65\xBD\x00\x6F\xBA\xBF\x00\xBD\x6F\xC7\x00\xE3\x65\xBA"

// "т.датчик"
#define TEMP_SENSOR                     "\xBF.\xE3\x61\xBF\xC0\xB8\xBA"

#endif /* LOCALE_RUSSIAN */

#ifndef SETTING_LCD_1602_I2C
#define SETTING_LCD_1602_I2C            "\0"
#endif

#ifndef SETTING_ADC_BUTTONS
#define SETTING_ADC_BUTTONS             "\0"
#endif

#ifndef SETTING_ENCODER
#define SETTING_ENCODER                 "\0"
#endif

#ifndef SETTING_ADC_FUEL_NORMALIZE
#define SETTING_ADC_FUEL_NORMALIZE      "\0"
#endif

#ifndef SETTING_KEY_SOUND
#define SETTING_KEY_SOUND               "\0"
#endif

#ifndef SETTING_SERVICE_ALARM
#define SETTING_SERVICE_ALARM           "\0"
#endif

#ifndef SETTING_DS3231_TEMP
#define SETTING_DS3231_TEMP             "\0"
#endif

#ifndef SETTING_TRIPC_DAY
#define SETTING_TRIPC_DAY               "\0"
#endif

#ifndef SETTING_INOUT_TEMP
#define SETTING_INOUT_TEMP              "\0"
#endif

#ifndef SETTING_TRIPB_MONTH
#define SETTING_TRIPB_MONTH             "\0"
#endif

#ifndef SETTING_INSTANT_FUEL_AVERAGE
#define SETTING_INSTANT_FUEL_AVERAGE    "\0"
#endif

#define SETTING_DUMMY                   "\0"

#define SETTINGS_BITS_ARRAY             \
            SETTING_PAIRPAR_INJ         \
            SETTING_INSTANT_FUEL_AVERAGE\
            SETTING_KEY_SOUND           \
            SETTING_SERVICE_ALARM       \
            SETTING_DUMMY               \
            SETTING_TRIPB_MONTH         \
            SETTING_TRIPC_DAY           \
            SETTING_INOUT_TEMP          \
            SETTING_DS3231_TEMP         \
            SETTING_ADC_FUEL_NORMALIZE  \
            SETTING_DUMMY               \
            SETTING_DUMMY               \
            SETTING_DUMMY               \
            SETTING_LCD_1602_I2C        \
            SETTING_ADC_BUTTONS         \
            SETTING_ENCODER             \

// symbols

#if defined(LCD_1602) || defined(LCD_1602_I2C)

#define SYMBOL_POS_KMH    0x00, 0x01
#define SYMBOL_POS_OMIN   0x02, 0x03
#define SYMBOL_POS_LKM    0x04, 0x05
#define SYMBOL_POS_LH     0x06, 0x07

#if !defined(LOCALE_RUSSIAN)
#define SYMBOL_POS_HOUR   'h'
#define SYMBOL_POS_LITR   'l'
#define SYMBOL_POS_VOLT   'V'
#define SYMBOL_POS_KM     'k', 'm'
#define SYMBOL_POS_SEC    's'
#define SYMBOL_POS_CELS   0xDF
#define SYMBOL_POS_MIN    '>'
#define SYMBOL_POS_MAX    '<'
#define SYMBOL_POS_MS     'm', 's'
#define SYMBOL_POS_PLUS   '+'
#define SYMBOL_POS_MINUS  '-'
#define SYMBOL_POS_RANGE  '>'
#else
#define SYMBOL_POS_HOUR   0xC0
#define SYMBOL_POS_LITR   0xBB
#define SYMBOL_POS_VOLT   0xB3
#define SYMBOL_POS_KM     0xBA, 0xBC
#define SYMBOL_POS_SEC    0x63
#define SYMBOL_POS_CELS   0xDF
#define SYMBOL_POS_MIN    '>'
#define SYMBOL_POS_MAX    '<'
#define SYMBOL_POS_MS     0xBC, 0x63
#define SYMBOL_POS_PLUS   '+'
#define SYMBOL_POS_MINUS  '-'
#define SYMBOL_POS_RANGE  '>'
#endif

#elif defined(LCD_SSD1322_1602)

#define SYMBOL_POS_KMH    0x00, 0x01
#define SYMBOL_POS_OMIN   0x02, 0x03
#define SYMBOL_POS_LKM    0x04, 0x05
#define SYMBOL_POS_LH     0x06, 0x07
#define SYMBOL_POS_HOUR   0x08
#define SYMBOL_POS_LITR   0x09
#define SYMBOL_POS_VOLT   0x0A
#define SYMBOL_POS_KM     0x0B, 0x0C
#define SYMBOL_POS_SEC    0x0D
#define SYMBOL_POS_CELS   0x0E
#define SYMBOL_POS_MIN    '>'
#define SYMBOL_POS_MAX    '<'
#define SYMBOL_POS_MS     0x0F, 0x10
#define SYMBOL_POS_RANGE  '>'
#define SYMBOL_POS_PLUS   '+'
#define SYMBOL_POS_MINUS  '-'

#elif defined(LCD_SSD1306_1602)

#define SYMBOL_POS_KMH    0x00, 0x01
#define SYMBOL_POS_OMIN   0x02, 0x03
#define SYMBOL_POS_LKM    0x04, 0x05
#define SYMBOL_POS_LH     0x06, 0x07
#define SYMBOL_POS_HOUR   'h'
#define SYMBOL_POS_LITR   'l'
#define SYMBOL_POS_VOLT   'v'
#define SYMBOL_POS_KM     0x08, 0x09
#define SYMBOL_POS_SEC    's'
#define SYMBOL_POS_CELS   0x0C
#define SYMBOL_POS_MIN    0x13
#define SYMBOL_POS_MAX    0x12
#define SYMBOL_POS_MS     'm', 's'
#define SYMBOL_POS_RANGE  0x0A, 0x0B
#define SYMBOL_POS_PLUS   '+'
#define SYMBOL_POS_MINUS  '-'

#endif

#define _SYMBOL_POS_KMH   0xFF, SYMBOL_POS_KMH,
#define _SYMBOL_POS_OMIN  0xFF, SYMBOL_POS_OMIN,
#define _SYMBOL_POS_LKM   0xFF, SYMBOL_POS_LKM,
#define _SYMBOL_POS_LH    0xFF, SYMBOL_POS_LH,
#define _SYMBOL_POS_HOUR  0xFF, SYMBOL_POS_HOUR,
#define _SYMBOL_POS_LITR  0xFF, SYMBOL_POS_LITR,
#define _SYMBOL_POS_VOLT  0xFF, SYMBOL_POS_VOLT,
#define _SYMBOL_POS_KM    0xFF, SYMBOL_POS_KM,
#define _SYMBOL_POS_SEC   0xFF, SYMBOL_POS_SEC,
#define _SYMBOL_POS_CELS  0xFF, SYMBOL_POS_CELS,
#define _SYMBOL_POS_MIN   0xFF, SYMBOL_POS_MIN,
#define _SYMBOL_POS_MAX   0xFF, SYMBOL_POS_MAX,
#define _SYMBOL_POS_MS    0xFF, SYMBOL_POS_MS,
#if defined(CONTINUOUS_DATA_SUPPORT)
#define _SYMBOL_POS_RANGE 0xFF, SYMBOL_POS_RANGE,
#else
#define _SYMBOL_POS_RANGE
#endif
#if !defined(UI_16X2_LEGACY)
#define _SYMBOL_POS_PLUS  0xFF, SYMBOL_POS_PLUS,
#define _SYMBOL_POS_MINUS 0xFF, SYMBOL_POS_MINUS,
#else
#define _SYMBOL_POS_PLUS
#define _SYMBOL_POS_MINUS
#endif
#define _SYMBOL_POS_NONE  0xFF,

#define SYMBOLS_ARRAY {           \
        _SYMBOL_POS_KMH           \
        _SYMBOL_POS_OMIN          \
        _SYMBOL_POS_LKM           \
        _SYMBOL_POS_LH            \
        _SYMBOL_POS_HOUR          \
        _SYMBOL_POS_LITR          \
        _SYMBOL_POS_VOLT          \
        _SYMBOL_POS_KM            \
        _SYMBOL_POS_SEC           \
        _SYMBOL_POS_CELS          \
        _SYMBOL_POS_MIN           \
        _SYMBOL_POS_MAX           \
        _SYMBOL_POS_MS            \
        _SYMBOL_POS_RANGE         \
        _SYMBOL_POS_PLUS          \
        _SYMBOL_POS_MINUS         \
        _SYMBOL_POS_NONE          \
        0xFF                      \
}                                 \

extern PROGMEM const char config_menu_fuel_constant[];
extern PROGMEM const char config_menu_vss_constant[];
extern PROGMEM const char config_menu_total_trip[];
extern PROGMEM const char config_menu_voltage_adjust[];
extern PROGMEM const char config_menu_settings_bits[];

#ifdef CONFIG_MENU_TEMP_SENSORS
extern PROGMEM const char config_menu_temp_sensors[];
#endif

#ifdef CONFIG_MENU_SERVICE_COUNTERS
extern PROGMEM const char config_menu_service_counters[];
#endif

#ifdef CONFIG_MENU_MIN_SPEED
extern PROGMEM const char config_menu_min_speed[];
#endif

#ifdef CONFIG_MENU_LCD_CONTRAST
extern PROGMEM const char config_menu_lcd_contrast[];
#endif

#ifdef CONFIG_MENU_FUEL_TANK
extern PROGMEM const char config_menu_fuel_tank[];
#endif

extern PROGMEM const char config_menu_version_info[];

extern PROGMEM const char symbols_array[];
extern PROGMEM const char trips_array[];

extern PROGMEM const char version_string[];

extern PROGMEM const char empty_string[];
extern PROGMEM const char no_time_string[];
extern PROGMEM const char trip_string[];
extern PROGMEM const char on_off_array[];
extern PROGMEM const char time_correction_string[];
extern PROGMEM const char reset_string[];

#ifdef MIN_MAX_VOLTAGES_SUPPORT
extern PROGMEM const char voltage_string[];
#endif

#ifdef CONTINUOUS_DATA_SUPPORT
extern PROGMEM const char continuous_data_string[];
#endif

#ifdef EXTENDED_ACCELERATION_MEASUREMENT
extern PROGMEM const char accel_meas_array[];
extern PROGMEM const char accel_meas_timing_string[];
#else
extern PROGMEM const char accel_meas_string[];
#endif

extern PROGMEM const char accel_meas_wait_string[];
extern PROGMEM const char timeout_string[];

#ifdef SERVICE_COUNTERS_CHECKS_SUPPORT
extern PROGMEM const char warning_string[];
#endif

extern PROGMEM const char config_menu_title_string[];
extern PROGMEM const char config_menu_array[];
extern PROGMEM const char service_counters_array[];

extern PROGMEM const char settings_bits_array[];

#ifdef TEMPERATURE_SUPPORT
extern PROGMEM const char temp_sensors_array[];
#ifdef DS18B20_CONFIG_EXT
extern PROGMEM const char temp_no_sensors[];
extern PROGMEM const char temp_sensor_string[];
#endif
#endif

extern PROGMEM const char day_of_week_array[];
extern PROGMEM const char month_array[];

#ifdef JOURNAL_SUPPORT
extern PROGMEM const char journal_viewer_string[];
extern PROGMEM const char journal_viewer_items_array[];
extern PROGMEM const char journal_viewer_no_items_string[];
#endif

#endif	/* LOCALE_H */
