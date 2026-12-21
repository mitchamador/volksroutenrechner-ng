#ifdef CUSTOM_VERSION
#include "version_custom.h"
#else

#ifndef VERSION_H
#define VERSION_H

#define VERSION "00:00 01.01.2026"

#define VERSION_MINUTE_BCD 0x00
#define VERSION_HOUR_BCD 0x00
#define VERSION_DAY_OF_WEEK_BCD 0x04
#define VERSION_DAY_OF_MONTH_BCD 0x01
#define VERSION_MONTH_BCD 0x01
#define VERSION_YEAR_BCD 0x26
#define VERSION_YEAR 26
#endif /* VERSION_H */

#endif
