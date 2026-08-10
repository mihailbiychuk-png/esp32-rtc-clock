#pragma once

#include <stddef.h>
#include "esp_err.h"
#include "ds1302.h"

esp_err_t clock_init(void);

esp_err_t clock_get_string(char *buffer, size_t size);
esp_err_t clock_get_time(void);

esp_err_t clock_add_minute(void);
esp_err_t clock_sub_minute(void);

esp_err_t clock_add_hour(void);
esp_err_t clock_sub_hour(void);