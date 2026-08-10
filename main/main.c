#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "time.h"
#include "lcd.h"
#include "clock.h"
#include "esp_log.h"
#include "buttons.h"


#define MINUS_MIN_BTN GPIO_NUM_33
#define PLUS_MIN_BTN GPIO_NUM_13
#define MINUS_HOUR_BTN GPIO_NUM_34
#define PLUS_HOUR_BTN GPIO_NUM_32


char buffer[17];

void displayTask(void *arg);
void timeButtonsTask(void *arg);

static const char *CLK_TAG = "CLK";

void app_main(void)
{
    clock_init();
    
    buttons_init();

    vTaskDelay(pdMS_TO_TICKS(100));
    ESP_ERROR_CHECK(lcd_init());

    xTaskCreate(displayTask, "displayTask", 2048, NULL, 5, NULL);
    xTaskCreate(timeButtonsTask, "timeButtonsTask", 2048, NULL, 5, NULL);
}


void displayTask(void *arg)
{
    char buffer[17];

    while (1)
    {
        esp_err_t err = clock_get_string(buffer, sizeof(buffer));

        if (err == ESP_OK)
        {
            lcd_print(4, 0, buffer);
        }
        else
        {
            ESP_LOGE(
                CLK_TAG,
                "RTC read failed: %s",
                esp_err_to_name(err)
            );
        }

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

void timeButtonsTask(void *arg)
{
    while(1)
    {
        if(buttons_plus_min_pressed())
        {
            clock_add_minute();
        }else if(buttons_minus_min_pressed())
        {
            clock_sub_minute();
        }else{}

        if(buttons_plus_hour_pressed())
        {
            clock_add_hour();
        }else if(buttons_minus_hour_pressed())
        {
            clock_sub_hour();
        }else{}

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}


