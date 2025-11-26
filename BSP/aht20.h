#ifndef __AHT20_HPP__
#define __AHT20_HPP__

#include <cstdint>

#include "i2c_bus.h"

class AHT20
{
private:
    I2CBus &bus;  // 引用共享总线对象
    uint8_t addr; // 设备地址

    constexpr static uint8_t DEFAULT_I2C_ADDRESS = 0x38; // AHT20器件地址

    constexpr static uint8_t REG_INIT = 0xBE;       // 初始化
    constexpr static uint8_t REG_SOFT_RESET = 0xBA; // 软复位
    constexpr static uint8_t REG_START_TEST = 0xAC; // 开始测试

    void msleep(int ms);
    
    int write_reg(uint8_t reg_addr, const uint8_t *data_ptr, uint16_t len);
    int read_reg(uint8_t reg_addr, uint8_t *data_ptr, uint16_t len);

public:
    /* 允许调用者指定设备节点，默认 i2c-1 */
    explicit AHT20(I2CBus &i2c_bus, uint8_t slave_addr = DEFAULT_I2C_ADDRESS);
    ~AHT20();

    uint8_t read_status(void);
    uint8_t read_cal_enable(void);
    void read_data(uint32_t *ct); // 读取AHT10的温度和湿度数据
    void read_data(float &temperature, float &humidity);
    uint8_t init(void);
};

#endif /* __AHT20_H__ */