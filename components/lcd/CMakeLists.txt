idf_component_register(
    SRCS "lcd.c"
    INCLUDE_DIRS "."
    REQUIRES hd44780 pcf8574 i2cdev
)