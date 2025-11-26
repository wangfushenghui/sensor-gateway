#include "aht20.h"

#include <stdexcept>

#include <cstdio>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include <time.h>

AHT20::AHT20(I2CBus &i2c_bus, uint8_t slave_addr) : bus(i2c_bus), addr(slave_addr) {}

AHT20::~AHT20()
{
}

void AHT20::msleep(int ms)
{
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000;
    nanosleep(&ts, NULL);
}

/**
 * @brief  向IIC设备的寄存器连续写入数据，带超时重试设置，供mpu接口调用
 * @param  Address: IIC设备地址
 * @param  RegisterAddr: 寄存器地址
 * @param  RegisterLen: 要写入数据的长度
 * @param  RegisterValue: 要指向写入数据的指针
 * @retval 0正常，非0异常
 */
inline int AHT20::write_reg(uint8_t reg_addr, const uint8_t *data_ptr, uint16_t len)
{
    if (!data_ptr || len == 0)
        return -1; // 参数检查

    return bus.mem_write(addr, reg_addr, data_ptr, len);
}

/**
 * @brief  向IIC设备的寄存器连续读出数据,带超时重试设置，供mpu接口调用
 * @param  Address: IIC设备地址
 * @param  RegisterAddr: 寄存器地址
 * @param  RegisterLen: 要读取的数据长度
 * @param  RegisterValue: 指向存储读出数据的指针
 * @retval 0正常，非0异常
 */
inline int AHT20::read_reg(uint8_t reg_addr, uint8_t *data_ptr, uint16_t len)
{
    if (!data_ptr || len == 0)
        return -1; // 参数错误

    return bus.mem_read(addr, reg_addr, data_ptr, len);
}

uint8_t AHT20::read_status(void)
{
    uint8_t Byte_first;
    read_reg(0x00, &Byte_first, 1);

    return Byte_first;
}

uint8_t AHT20::read_cal_enable(void)
{
    uint8_t val = 0; // ret = 0,

    val = read_status();
    if ((val & 0x68) == 0x08) // 判断NOR模式和校准输出是否有效
        return 1;
    else
        return 0;
}

void AHT20::read_data(uint32_t *ct) // 读取AHT10的温度和湿度数据
{
    uint32_t RetuData = 0;
    uint16_t cnt = 0;
    uint8_t Data[10];
    uint8_t tmp[10];

    tmp[0] = 0x33;
    tmp[1] = 0x00;
    write_reg(REG_START_TEST, tmp, 2); // P0 口中断不使能
    msleep(75);                            // 等待75ms

    cnt = 0;
    while (((read_status() & 0x80) == 0x80)) // 等待忙状态结束
    {
        msleep(1);
        if (cnt++ >= 100)
        {
            break;
        }
    }

    read_reg(0x00, Data, 7);

    RetuData = 0;
    RetuData = (RetuData | Data[1]) << 8;
    RetuData = (RetuData | Data[2]) << 8;
    RetuData = (RetuData | Data[3]);
    RetuData = RetuData >> 4;
    ct[0] = RetuData;

    RetuData = 0;
    RetuData = (RetuData | Data[3]) << 8;
    RetuData = (RetuData | Data[4]) << 8;
    RetuData = (RetuData | Data[5]);
    RetuData = RetuData & 0xfffff;
    ct[1] = RetuData;
}

void AHT20::read_data(float &temperature, float &humidity) // 读取AHT10的温度和湿度数据
{
    uint32_t th_data[2] = {0, 0};

    read_data(th_data);                                                       // 读取温度和湿度
    humidity = th_data[0] * 1000.0 / 1024 / 1024 * 10 / 100.0;                // 计算得到湿度值
    temperature = (th_data[1] * 200.0 * 10 / 1024 / 1024 - 500) * 10 / 100.0; // 计算得到温度值
}

// 初始化AHT20
uint8_t AHT20::init(void)
{
    uint8_t count;
    uint8_t tmp[10];

    tmp[0] = 0x08;
    tmp[1] = 0x00;
    write_reg(REG_INIT, tmp, 2); // P0 口中断不使能

    msleep(100);
    count = 0;

    while (read_cal_enable() == 0) // 需要等待状态字status的Bit[3]=1时才去读数据。如果Bit[3]不等于1 ，发软件复位0xBA给AHT10，再重新初始化AHT10，直至Bit[3]=1
    {
        write_reg(REG_SOFT_RESET, tmp, 0);
        msleep(200);

        write_reg(REG_INIT, tmp, 2);

        count++;
        if (count >= 10)
            return 0;
        msleep(100);
    }
    return 1;
}
