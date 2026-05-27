#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c.h"
#include "ssd1306.h"

#define OLED_I2C_ADDR    0x3C
#define OLED_WIDTH       128
#define OLED_HEIGHT      64

#define I2C_MASTER_SCL_IO           15
#define I2C_MASTER_SDA_IO           16
#define I2C_MASTER_NUM              0
#define I2C_MASTER_FREQ_HZ          400000

static ssd1306_dev_t ssd1306_dev = NULL;

static void i2c_master_init()
{
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ,
    };
    i2c_param_config(I2C_MASTER_NUM, &conf);
    i2c_driver_install(I2C_MASTER_NUM, conf.mode, 0, 0, 0);
}

static void i2c_scan()
{
    printf("Scanning I2C bus...\n");
    int ret;
    uint8_t addr;
    int found = 0;
    for (addr = 1; addr < 128; addr++) {
        i2c_cmd_handle_t cmd = i2c_cmd_link_create();
        i2c_master_start(cmd);
        i2c_master_write_byte(cmd, (addr << 1) | I2C_MASTER_WRITE, true);
        i2c_master_stop(cmd);
        ret = i2c_master_cmd_begin(I2C_MASTER_NUM, cmd, 1000 / portTICK_PERIOD_MS);
        i2c_cmd_link_delete(cmd);
        if (ret == ESP_OK) {
            printf("Found device at 0x%02X\n", addr);
            found++;
        }
    }
    if (found == 0) {
        printf("No I2C devices found!\n");
    }
}

void app_main(void)
{
    printf("OLED Hello World Example\n");

    i2c_master_init();
    i2c_scan();

    ssd1306_dev = ssd1306_init(I2C_MASTER_NUM, OLED_I2C_ADDR, OLED_WIDTH, OLED_HEIGHT);
    if (ssd1306_dev == NULL) {
        printf("SSD1306 initialization failed\n");
        return;
    }

    ssd1306_clear_screen(ssd1306_dev, 0x00);
    ssd1306_display_text(ssd1306_dev, 0, "s",1, false);
    //s
    while (1) {
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}
