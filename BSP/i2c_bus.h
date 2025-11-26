#ifndef I2C_BUS_H_
#define I2C_BUS_H_

#include <mutex>
#include <cstdint>

class I2CBus
{
private:
    int fd;
    std::mutex mtx; // 关键：保护总线的互斥锁，与fd生命周期绑定

public:
    explicit I2CBus(const char *dev_path);
    ~I2CBus();

    // 禁止拷贝（防止fd被重复close）
    I2CBus(const I2CBus &) = delete;
    I2CBus &operator=(const I2CBus &) = delete;

    int transfer(uint8_t slave_addr, const uint8_t *tx, size_t tx_len, uint8_t *rx, size_t rx_len);

    /**
     * @brief I2C寄存器写入（支持多字节地址）
     * @param dev_addr   设备地址 (7位)
     * @param mem_addr   寄存器地址
     * @param mem_size   寄存器地址长度（通常为1，表示8位地址）
     * @param data       要写入的数据缓冲区
     * @param data_size  数据长度
     * @return 0 成功, 负数 错误码(-errno)
     */
    int mem_write(uint8_t dev_addr,
                  uint16_t mem_addr, uint16_t mem_size,
                  const uint8_t *data, uint16_t data_size);

    /**
     * @brief I2C寄存器读取（支持多字节地址）
     * @param dev_addr   设备地址 (7位)
     * @param mem_addr   寄存器地址
     * @param mem_size   寄存器地址长度（通常为1）
     * @param data       读取数据缓冲区
     * @param data_size  要读取的长度
     * @return 0 成功, 负数 错误码(-errno)
     */
    int mem_read(uint8_t dev_addr,
                 uint16_t mem_addr, uint16_t mem_size,
                 uint8_t *data, uint16_t data_size);

    // 为方便使用，提供8位地址的重载版本
    
    /**
     * @brief I2C寄存器写入（支持多字节地址）
     * @param dev_addr   设备地址 (7位)
     * @param mem_addr   寄存器地址
     * @param data       要写入的数据缓冲区
     * @param data_size  数据长度
     * @return 0 成功, 负数 错误码(-errno)
     */
    int mem_write(uint8_t dev_addr, uint8_t reg_addr, const uint8_t *data, uint16_t len) {
        return mem_write(dev_addr, reg_addr, 1, data, len);
    }
    
    /**
     * @brief I2C寄存器读取（支持多字节地址）
     * @param dev_addr   设备地址 (7位)
     * @param mem_addr   寄存器地址
     * @param data       读取数据缓冲区
     * @param data_size  要读取的长度
     * @return 0 成功, 负数 错误码(-errno)
     */
    int mem_read(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len) {
        return mem_read(dev_addr, reg_addr, 1, data, len);
    }
};

#endif /* I2C_BUS_H_ */
