#pragma once

#include "esp_err.h"
#include <stdbool.h>

void buttons_init(void);

bool buttons_plus_min_pressed(void);
bool buttons_minus_min_pressed(void);
bool buttons_plus_hour_pressed(void);
bool buttons_minus_hour_pressed(void);