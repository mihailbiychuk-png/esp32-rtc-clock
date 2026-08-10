#include "lcd.h"

#include "i2cdev.h"
#include "pcf8574.h"
#include "hd44780.h"
#include "driver/gpio.h"

#define I2C_SDA_PIN GPIO_NUM_21
#define I2C_SCL_PIN GPIO_NUM_22
#define LCD_I2C_ADDR 0x27

static esp_err_t lcd_write(
    const hd44780_t *lcd,
    uint8_t data
);

static i2c_dev_t pcf = {0};
static hd44780_t lcd =
{
    .write_cb = lcd_write,
    .pins = 
    {
        .rs = 0,
        .e  = 2,
        .d4 = 4,
        .d5 = 5,
        .d6 = 6,
        .d7 = 7,
        .bl = 3
    },
    .backlight = true,
    .font = HD44780_FONT_5X8,
    .lines = 2

};

static esp_err_t pcf_init(i2c_dev_t *pcf)
{
    return pcf8574_init_desc(
        pcf,
        LCD_I2C_ADDR,
        I2C_NUM_0,
        I2C_SDA_PIN,
        I2C_SCL_PIN
    );
}

esp_err_t lcd_init(void)
{
    esp_err_t err;

    err = i2cdev_init();
    if (err != ESP_OK)
    {
        return err;
    }


    err = pcf_init(&pcf);
    if (err != ESP_OK)
    {
        return err;
    }

    return hd44780_init(&lcd);
}

static esp_err_t lcd_write(
    const hd44780_t *lcd,
    uint8_t data
)
{
    (void)lcd;

    return pcf8574_port_write(&pcf, data);

}

esp_err_t lcd_clear(void)
{
    return hd44780_clear(&lcd);
}

esp_err_t lcd_print(uint8_t col, uint8_t row, const char *text)
{
    esp_err_t err = hd44780_gotoxy(&lcd, col, row);

    if (err != ESP_OK)
    {
        return err;
    }

    return hd44780_puts(&lcd, text);
}

esp_err_t lcd_backlight(bool on)
{
    return hd44780_switch_backlight(&lcd, on);
}

esp_err_t lcd_display(bool on)
{
     return hd44780_control(&lcd, on, false, false);
}

