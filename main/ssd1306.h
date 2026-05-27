#ifndef SSD1306_H
#define SSD1306_H

#include "driver/i2c.h"

typedef struct {
    i2c_port_t i2c_num;
    uint8_t address;
    uint8_t width;
    uint8_t height;
} ssd1306_handle_t;

typedef ssd1306_handle_t* ssd1306_dev_t;

ssd1306_dev_t ssd1306_init(i2c_port_t i2c_num, uint8_t addr, uint8_t width, uint8_t height);
void ssd1306_clear_screen(ssd1306_dev_t dev, uint8_t fill);
void ssd1306_display_text(ssd1306_dev_t dev, uint8_t row, const char *text, uint8_t len, bool invert);

#endif