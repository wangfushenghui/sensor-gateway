#include <gpiod.h>
#include <cstdio>
#include <unistd.h>
#include <stdlib.h>
#include <cstdint>

#include <time.h>

#include "BSP/aht20.h"
#include "BSP/i2c_bus.h"
#include "BSP/bmp280.h"

I2CBus i2c_bus("/dev/i2c-7");

void sleep_ms(uint32_t ms)
{
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000;
    nanosleep(&ts, NULL);
}

BMP280 bmp280(i2c_bus, BMP280::I2cAddr::ADO_HIGH,
           &sleep_ms, &printf);

void bmp280_test()
{
    if (bmp280.init() != 0)
    {
        printf("bmp280 init error!\r\n");
        return;
    }

}

// ------------------------------------------------

int main(int argc, char **argv)
{

    AHT20 aht20(i2c_bus);
    // AHT20 aht20(i2c_bus, 0x38);

    uint8_t ret = aht20.init();
    if (ret == 0)
    {
        printf("AHT20 init error!\r\n");
    }

    sleep_ms(1000);

    bmp280_test();
    // --------------------------------------------

    float temp, hum;

    float press, sea_level_press;

    uint16_t loop_count = 100;
    while (loop_count > 0)
    {
        /* 读取 ATH20 传感器数据*/
        while (aht20.read_cal_enable() == 0)
        {
            aht20.init(); // 如果为0再使能一次
            sleep_ms(30);
            printf("==========aht20.read_cal_enable=0,retry\r\n");
        }

        aht20.read_data(temp, hum); // 读取温度和湿度
        printf("temp:%.02f, hum:%.02f\r\n", temp, hum);

        if (bmp280.read(&temp, &press) == 0)
        {
            printf("temp:%.02f, press:%.02f\r\n", temp, press);
        }

        if (bmp280.read(&temp, &press, &sea_level_press) == 0)
        {
            printf("temp:%.02f, press:%.02f, sea_level_press:%.02f\r\n", temp, press, sea_level_press);
        }

        sleep_ms(1000);
        loop_count--;
    }

    return 0;
}