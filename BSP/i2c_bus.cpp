#include "i2c_bus.h"

#include <stdexcept>
#include <vector>
#include <cstring>

#include <mutex>
#include <cstdio>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>

I2CBus::I2CBus(const char *dev_path) : fd(-1)
{
    fd = open(dev_path, O_RDWR);
    if (fd < 0) {
        throw std::runtime_error(std::string("I2C open failed: ") + 
                                 dev_path + ", " + strerror(errno));
    }

    // 检查ioctl返回值（商业级要求）
    if (ioctl(fd, I2C_TIMEOUT, 1000) < 0) {
        close(fd);
        throw std::runtime_error("Failed to set I2C timeout");
    }
    if (ioctl(fd, I2C_RETRIES, 3) < 0) {
        close(fd);
        throw std::runtime_error("Failed to set I2C retries");
    }
}

I2CBus::~I2CBus()
{
    if (fd >= 0) {
        close(fd);
    }
}

// 唯一对外接口：原子传输
int I2CBus::transfer(uint8_t slave_addr,
                     const uint8_t *tx, size_t tx_len,
                     uint8_t *rx, size_t rx_len)
{
    // RAII自动上锁，作用域结束自动释放
    std::lock_guard<std::mutex> lock(mtx);

    struct i2c_msg msgs[2];
    struct i2c_rdwr_ioctl_data msgset = {
        .msgs = msgs,
        .nmsgs = 0};

    // 写阶段
    if (tx_len > 0)
    {
        msgs[msgset.nmsgs].addr = slave_addr;
        msgs[msgset.nmsgs].flags = 0; // 写
        msgs[msgset.nmsgs].len = tx_len;
        msgs[msgset.nmsgs].buf = const_cast<uint8_t *>(tx);
        msgset.nmsgs++;
    }

    // 读阶段
    if (rx_len > 0)
    {
        msgs[msgset.nmsgs].addr = slave_addr;
        msgs[msgset.nmsgs].flags = I2C_M_RD; // 读
        msgs[msgset.nmsgs].len = rx_len;
        msgs[msgset.nmsgs].buf = rx;
        msgset.nmsgs++;
    }

    // I2C_RDWR是原子操作，内核会保证总线不被抢占
    if (ioctl(fd, I2C_RDWR, &msgset) < 0)
    {
        return -errno; // 返回负的错误码
    }
    return 0;
}

// ===== 寄存器写入实现 =====
int I2CBus::mem_write(uint8_t dev_addr, uint16_t mem_addr, uint16_t mem_size,
                      const uint8_t *data, uint16_t data_size)
{
    if (!data && data_size > 0) {
        return -EINVAL;
    }

    // 使用vector自动管理缓冲区，避免手动new/delete
    std::vector<uint8_t> buffer(mem_size + data_size);

    // 填充寄存器地址（大端序）
    for (int i = 0; i < mem_size; ++i) {
        buffer[i] = static_cast<uint8_t>(mem_addr >> ((mem_size - 1 - i) * 8));
    }

    // 填充数据
    if (data_size > 0) {
        memcpy(buffer.data() + mem_size, data, data_size);
    }

    // 调用通用传输接口（纯写操作）
    return transfer(dev_addr, buffer.data(), buffer.size(), nullptr, 0);
}

// ===== 寄存器读取实现 =====
int I2CBus::mem_read(uint8_t dev_addr, uint16_t mem_addr, uint16_t mem_size,
                     uint8_t *data, uint16_t data_size)
{
    if (!data || data_size == 0) {
        return -EINVAL;
    }

    // 寄存器地址缓冲区
    std::vector<uint8_t> addr_buffer(mem_size);

    // 填充地址（大端序）
    for (int i = 0; i < mem_size; ++i) {
        addr_buffer[i] = static_cast<uint8_t>(mem_addr >> ((mem_size - 1 - i) * 8));
    }

    // 复用transfer的写-读原子操作
    // 内核会自动产生 REPEATED START 信号
    return transfer(dev_addr, addr_buffer.data(), mem_size, data, data_size);
}