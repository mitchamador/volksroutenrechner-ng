#ifndef LCD_SSD1306_1602_H
#define LCD_SSD1306_1602_H

#include "lcd.h"

#define LCD_BUFFERED
#define LCD_I2C_ADDRESS    0x78 // Or 0x7A (depending on the SA0 pin on your board)

static const uint8_t SSD1306_init_commands[] PROGMEM = {
   0xAE,          // display off
   0xD5, 0x80,    // Clock div
   0xA8, 0x1F,    // Set multiplex
   0xD3, 0x00,    // --no offset
   0x40,          // Set display offset
   0x8D, 0x14,    // Set charge pump
   0x20, 0x02,    // Set page addressing mode
   0xA1,          // Reverse mapping
   0xC8,          // Decrement
   0xDA, 0x02,    // Set com pins
   0x81, 0x7F,    // contast value
   0xD9, 0xF1,    // 0x1F Precharge
   0xDB, 0x40,    // Precharge
   0x2E,          // Deactivate scroll
   0xA4,          // Display resume
   0xA6,          // Normal display
   0xAF,          // Display on
};

void SSD1306_set_page_column(uint8_t page, uint8_t col);
void SSD1306_write_command(uint8_t cmd);
void SSD1306_write_data(uint8_t data);
void SSD1306_start_data_transfer(void);
void SSD1306_end_data_transfer(void);

#endif
