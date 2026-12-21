#ifndef EEPROM_JOURNAL_H
#define	EEPROM_JOURNAL_H

#if defined(JOURNAL_EEPROM_INTERNAL)

#include "journal.h"

// Journal image. Default: empty (zeroed), so there is no "JOURTRIP" mark and
// journal_check_eeprom() formats the journal on first start. With CUSTOM_EEPROM
// "journal_eeprom_custom.h" (not tracked, see .gitignore) may define
// EEPROM_JOURNAL_DATA instead: a comma-separated byte list of at most
// J_EEPROM_LENGTH bytes (/* */ comments only, see eeprom.h).
#if defined(CUSTOM_EEPROM)
#include "journal_eeprom_custom.h"
#endif
#ifndef EEPROM_JOURNAL_DATA
#define EEPROM_JOURNAL_DATA 0
#endif

volatile const char ee_journal_data[J_EEPROM_LENGTH] EEMEM = {
  EEPROM_JOURNAL_DATA
};

#endif

#endif	/* EEPROM_JOURNAL_H */
