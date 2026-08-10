#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"

esp_err_t lcd_init(void);
esp_err_t lcd_clear(void);
esp_err_t lcd_print(uint8_t col, uint8_t row, const char *text);
esp_err_t lcd_backlight(bool on);
esp_err_t lcd_display(bool on);