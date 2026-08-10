#include "clock.h"

#include "driver/gpio.h"

#define DS_CE_PIN  GPIO_NUM_18
#define DS_IO_PIN  GPIO_NUM_19
#define DS_CLK_PIN GPIO_NUM_23

static ds1302_t ds;
static struct tm rtc_time;

esp_err_t clock_init(void)
{
    ds.ce_pin = DS_CE_PIN;
    ds.io_pin = DS_IO_PIN;
    ds.sclk_pin = DS_CLK_PIN;

    esp_err_t err = ds1302_init(&ds);
    if (err != ESP_OK)
        return err;

    err = ds1302_start(&ds, true);
    if (err != ESP_OK)
        return err;

    return clock_get_time();
}


esp_err_t clock_get_time()
{
    return ds1302_get_time(&ds, &rtc_time);
}


esp_err_t clock_get_string(char *buffer, size_t size)
{
    esp_err_t err = clock_get_time();
    if (err != ESP_OK)
        return err;

    snprintf(
        buffer,
        size,
        "%02d:%02d:%02d",
        rtc_time.tm_hour,
        rtc_time.tm_min,
        rtc_time.tm_sec
    );

    return ESP_OK;
}


esp_err_t clock_add_minute(void)
{
    esp_err_t err = clock_get_time();
    if (err != ESP_OK)
        return err;

    rtc_time.tm_min++;

    return ds1302_set_time(&ds, &rtc_time);
}

esp_err_t clock_sub_minute(void)
{
    esp_err_t err = clock_get_time();
    if (err != ESP_OK)
        return err;

    rtc_time.tm_min--;

    return ds1302_set_time(&ds, &rtc_time);
}

esp_err_t clock_add_hour(void)
{
    esp_err_t err = clock_get_time();
    if (err != ESP_OK)
        return err;

    rtc_time.tm_hour++;

    return ds1302_set_time(&ds, &rtc_time);
}

esp_err_t clock_sub_hour(void)
{
    esp_err_t err = clock_get_time();
    if (err != ESP_OK)
        return err;

    rtc_time.tm_hour--;

    return ds1302_set_time(&ds, &rtc_time);
}