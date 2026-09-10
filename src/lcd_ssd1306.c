#include "core.h"
#include "lcd.h"

#if defined(LCD_SSD1306_1602)

#include "fonts/font8x16.h"

// Send a single configuration command
void SSD1306_write_command(uint8_t cmd) {
    I2C_Master_Start(LCD_I2C_ADDRESS);
    I2C_Master_Write(0x00); // Control byte: next byte is a command
    I2C_Master_Write(cmd);
    I2C_Master_Stop();
}

// Set cursor for Page Addressing Mode
void SSD1306_set_page_column(uint8_t page, uint8_t col) {
    SSD1306_write_command(0xB0 | (page & 0x0F));      // Set page (0-7)
    SSD1306_write_command(0x00 | (col & 0x0F));       // Column low nibble
    SSD1306_write_command(0x10 | ((col >> 4) & 0x0F)); // Column high nibble
}

// Wrappers for starting/ending a batch data transfer (used in flush_buffer)
void SSD1306_start_data_transfer() {
    I2C_Master_Start(LCD_I2C_ADDRESS);
    I2C_Master_Write(0x40); // Control byte: all following bytes are pixel data (RAM)
}

void SSD1306_end_data_transfer() {
    I2C_Master_Stop();
}

// Single write (in case it's needed outside of batch mode)
void SSD1306_write_data(uint8_t data) {
    I2C_Master_Write(data);
}

void LCD_init() {
   
   HW_delay_ms(100);

   // Compute array size at compile time
   const uint8_t num_commands = sizeof(SSD1306_init_commands) / sizeof(SSD1306_init_commands[0]);

   // Send all configuration commands in a loop
   for (uint8_t i = 0; i < num_commands; i++) {
      SSD1306_write_command(pgm_read_byte(&SSD1306_init_commands[i]));
   }

   // Pre-clear the entire graphics memory (all 8 pages) to remove garbage
   for (uint8_t p = 0; p < 8; p++) {
      SSD1306_set_page_column(p, 0);
      SSD1306_start_data_transfer();
      for (uint8_t c = 0; c < 128; c++) {
         SSD1306_write_data(0x00);
      }
      SSD1306_end_data_transfer();
   }
}

void LCD_set_contrast(uint8_t contrast) {
   SSD1306_write_command(0x81);     // Contrast setting command
   SSD1306_write_command(contrast); // Brightness value
}

void LCD_off() {
   // 1. Clear the current screen (optional, to avoid leaving artifacts in memory)
   // This proactively removes pixel afterglow before power is removed from the panel
   SSD1306_write_command(0xAE); // Enter sleep mode (Display OFF)

   // 2. Disable the charge pump for maximum power savings
   SSD1306_write_command(0x8D); 
   SSD1306_write_command(0x10); // 0x10 - Disable Charge Pump
}

void LCD_clear(void) {
    _memset(lcd_buf, ' ', LCD_WIDTH * 2);
}

static uint8_t current_visible_bank = 0;

//#define TEST

void LCD_flush_buffer() {
    // Determine the base page of the hidden bank (Bank 0 -> page 4, Bank 1 -> page 0)
    uint8_t base_page = (current_visible_bank == 0) ? 4 : 0;

    for (uint8_t row = 0; row < 2; row++) {
        uint8_t top_page = base_page + (row * 2);
        uint8_t bottom_page = top_page + 1;

        // =================================================================
        // 1. RENDER THE TOP HALF OF THE ROW (Page N)
        // =================================================================
        SSD1306_set_page_column(top_page, 0);
        SSD1306_start_data_transfer();
        
        for (uint8_t col_idx = 0; col_idx < LCD_WIDTH; col_idx++) {
            uint16_t txt_idx = (row * LCD_WIDTH) + col_idx;
            uint8_t ch = (uint8_t)lcd_buf[txt_idx];

            for (uint8_t i = 0; i < 8; i++) {
                uint8_t byte_val = pgm_read_byte(&font8x16[ch][i]);
                //uint8_t byte_val = current_visible_bank == 0 ? 0xFF : 0x00; // test

                // If this is the cursor position and blink mode is enabled
                if (txt_idx == lcd_cursor.pos && lcd_cursor.mode == LCD_BLINK_CURSOR_ON) {
                    byte_val = ~byte_val; 
                }

                SSD1306_write_data(byte_val);
            }
        }
        SSD1306_end_data_transfer();

        // =================================================================
        // 2. RENDER THE BOTTOM HALF OF THE ROW (Page N+1)
        // =================================================================
        SSD1306_set_page_column(bottom_page, 0);
        SSD1306_start_data_transfer();
        
        for (uint8_t col_idx = 0; col_idx < LCD_WIDTH; col_idx++) {
            uint16_t txt_idx = (row * LCD_WIDTH) + col_idx;
            uint8_t ch = (uint8_t)lcd_buf[txt_idx];

            for (uint8_t i = 8; i < 16; i++) {
                uint8_t byte_val = pgm_read_byte(&font8x16[ch][i]);
                //uint8_t byte_val = current_visible_bank == 0 ? 0xFF : 0x00; // test

                // Check cursor modifier for the bottom half of the glyph
                if (txt_idx == lcd_cursor.pos) {
                    if (lcd_cursor.mode == LCD_UNDERLINE_ON) {
                        byte_val |= 0xC0; // Two-line underline (bits D6 and D7)
                    } 
                    else if (lcd_cursor.mode == LCD_BLINK_CURSOR_ON) {
                        byte_val = ~byte_val; // Invert the bottom half
                    }
                }

                SSD1306_write_data(byte_val);
            }
        }
        SSD1306_end_data_transfer();
    }

    // =================================================================
    // 3. INSTANT HARDWARE MEMORY BANK SWITCH
    // =================================================================
    if (current_visible_bank == 0) {
        SSD1306_write_command(0x40 | 32); // Show rows 32-63 (Bank B)
        current_visible_bank = 1;
    } else {
        SSD1306_write_command(0x40 | 0);  // Show rows 0-31 (Bank A)
        current_visible_bank = 0;
    }
}

#endif
