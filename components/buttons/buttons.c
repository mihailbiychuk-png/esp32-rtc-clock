#include "buttons.h"
#include "driver/gpio.h"

#define MINUS_MIN_BTN GPIO_NUM_33
#define PLUS_MIN_BTN GPIO_NUM_13
#define MINUS_HOUR_BTN GPIO_NUM_34
#define PLUS_HOUR_BTN GPIO_NUM_32

void buttons_init(void)
{
    gpio_reset_pin(MINUS_MIN_BTN);
    gpio_reset_pin(PLUS_MIN_BTN);
    gpio_set_direction(MINUS_MIN_BTN, GPIO_MODE_INPUT);
    gpio_set_direction(PLUS_MIN_BTN, GPIO_MODE_INPUT);
    gpio_reset_pin(MINUS_HOUR_BTN);
    gpio_reset_pin(PLUS_HOUR_BTN);
    gpio_set_direction(MINUS_HOUR_BTN, GPIO_MODE_INPUT);
    gpio_set_direction(PLUS_HOUR_BTN, GPIO_MODE_INPUT);
}


bool buttons_plus_min_pressed(void)
{
    return gpio_get_level(PLUS_MIN_BTN) == 1;
}


bool buttons_minus_min_pressed(void)
{
    return gpio_get_level(MINUS_MIN_BTN) == 1;
}


bool buttons_plus_hour_pressed(void)
{
    return gpio_get_level(PLUS_HOUR_BTN) == 1;
}


bool buttons_minus_hour_pressed(void)
{
    return gpio_get_level(MINUS_HOUR_BTN) == 1;
}
