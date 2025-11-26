#ifndef BMP280_H
#define BMP280_H

#include <cstdint>
#include <string.h>

#include "i2c_bus.h"

class BMP280
{
private:
    /**
     * @brief bmp280 interface enumeration definition
     */
    enum class BusType : uint8_t
    {
        INTERFACE_IIC = 0x00, /**< iic interface */
        INTERFACE_SPI = 0x01, /**< spi interface */
    };

    I2CBus &i2c_bus;

    uint8_t iic_addr; /**< iic device address */
    BusType bus_type; /**< iic or spi interface */

    uint16_t t1;    /**< t1 register */
    int16_t t2;     /**< t2 register */
    int16_t t3;     /**< t3 register */
    uint16_t p1;    /**< p1 register */
    int16_t p2;     /**< p2 register */
    int16_t p3;     /**< p3 register */
    int16_t p4;     /**< p4 register */
    int16_t p5;     /**< p5 register */
    int16_t p6;     /**< p6 register */
    int16_t p7;     /**< p7 register */
    int16_t p8;     /**< p8 register */
    int16_t p9;     /**< p9 register */
    int32_t t_fine; /**< inner register */

    uint8_t iic_read(uint8_t addr, uint8_t reg, uint8_t *buf, uint16_t len);
    uint8_t iic_write(uint8_t addr, uint8_t reg, uint8_t *buf, uint16_t len);

    uint8_t spi_read(uint8_t reg, uint8_t *buf, uint16_t len);
    uint8_t spi_write(uint8_t reg, uint8_t *buf, uint16_t len);

    uint8_t a_bus_read(uint8_t reg, uint8_t *buf, uint16_t len);
    uint8_t a_bus_write(uint8_t reg, uint8_t *buf, uint16_t len);
    uint8_t a_get_nvm_calibration(void);
    uint8_t a_compensate_temperature(uint32_t raw, float *output);
    uint8_t a_compensate_pressure(uint32_t raw, float *output);

public:
    /**
     * @brief bmp280 address enumeration definition
     */
    enum class I2cAddr : uint8_t
    {
        ADO_LOW = 0x76,  /**< ADO is low */
        ADO_HIGH = 0x77, /**< ADO is HIGH */
    };

    /**
     * @brief bmp280 status enumeration definition
     */
    typedef enum
    {
        STATUS_MEASURING = (1 << 3), /**< measuring */
        STATUS_IM_UPDATE = (1 << 0), /**< im update */
    } status_t;

    /**
     * @brief bmp280 oversampling enumeration definition
     */
    typedef enum
    {
        OVERSAMPLING_SKIP = 0x00, /**< oversampling x1 */
        OVERSAMPLING_x1 = 0x01,   /**< oversampling x1 */
        OVERSAMPLING_x2 = 0x02,   /**< oversampling x2 */
        OVERSAMPLING_x4 = 0x03,   /**< oversampling x4 */
        OVERSAMPLING_x8 = 0x04,   /**< oversampling x8 */
        OVERSAMPLING_x16 = 0x05,  /**< oversampling x16 */
    } oversampling_t;

    /**
     * @brief bmp280 mode enumeration definition
     */
    typedef enum
    {
        MODE_SLEEP = 0x00,  /**< sleep mode */
        MODE_FORCED = 0x01, /**< forced mode */
        MODE_NORMAL = 0x03, /**< normal mode */
    } mode_t;

    /**
     * @brief bmp280 standby time enumeration definition
     */
    typedef enum
    {
        STANDBY_TIME_0P5_MS = 0x00,  /**< 0.5ms */
        STANDBY_TIME_62P5_MS = 0x01, /**< 62.5ms */
        STANDBY_TIME_125_MS = 0x02,  /**< 125ms */
        STANDBY_TIME_250_MS = 0x03,  /**< 250ms */
        STANDBY_TIME_500_MS = 0x04,  /**< 500ms */
        STANDBY_TIME_1000_MS = 0x05, /**< 1000ms */
        STANDBY_TIME_2000_MS = 0x06, /**< 2000ms */
        STANDBY_TIME_4000_MS = 0x07, /**< 4000ms */
    } standby_time_t;

    /**
     * @brief bmp280 filter enumeration definition
     */
    typedef enum
    {
        FILTER_OFF = 0x00,      /**< off */
        FILTER_COEFF_2 = 0x01,  /**< coeff 2 */
        FILTER_COEFF_4 = 0x02,  /**< coeff 4 */
        FILTER_COEFF_8 = 0x03,  /**< coeff 8 */
        FILTER_COEFF_16 = 0x04, /**< coeff 16 */
    } filter_t;

    /**
     * @brief bmp280 spi wire enumeration definition
     */
    typedef enum
    {
        SPI_WIRE_4 = 0x00, /**< 4 wire */
        SPI_WIRE_3 = 0x01, /**< 3 wire */
    } spi_wire_t;

    void (*delay_ms)(uint32_t ms);                  /**< point to a delay_ms function address */
    int (*debug_print)(const char *const fmt, ...); /**< point to a debug_print function address */

    /**
     * @brief bmp280 information structure definition
     */
    struct info_t
    {
        char chip_name[32];         /**< chip name */
        char manufacturer_name[32]; /**< manufacturer name */
        char interface[8];          /**< chip interface name */
        float supply_voltage_min_v; /**< chip min supply voltage */
        float supply_voltage_max_v; /**< chip max supply voltage */
        float max_current_ma;       /**< chip max current */
        float temperature_min;      /**< chip min operating temperature */
        float temperature_max;      /**< chip max operating temperature */
        uint32_t driver_version;    /**< driver version */
    };

    BMP280(I2CBus &i2c_bus,
           I2cAddr addr = I2cAddr::ADO_HIGH,
           void (*delay_ms)(uint32_t ms) = nullptr,
           int (*debug_print)(const char *const fmt, ...) = nullptr);
    ~BMP280();

    /**
     * @defgroup base_driver bmp280 base driver function
     * @brief    bmp280 base driver modules
     * @ingroup  driver
     * @{
     */

    /**
     * @brief      get chip's information
     * @param[out] *info pointer to a bmp280 info structure
     * @return     status code
     *             - 0 success
     *             - 2 handle is NULL
     * @note       none
     */
    uint8_t info(info_t *info);

    /**
     * @brief     set the interface
     * @param[in] *handle pointer to a bmp280 handle structure
     * @param[in] interface chip interface
     * @return    status code
     *            - 0 success
     *            - 2 handle is NULL
     * @note      none
     */
    uint8_t set_interface(BusType interface);

    /**
     * @brief      get the interface
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *interface pointer to a chip interface buffer
     * @return     status code
     *             - 0 success
     *             - 2 handle is NULL
     * @note       none
     */
    uint8_t get_interface(BusType *interface);

    /**
     * @brief     set the iic address pin
     * @param[in] *handle pointer to a bmp280 handle structure
     * @param[in] addr_pin iic address pin
     * @return    status code
     *            - 0 success
     *            - 2 handle is NULL
     * @note      none
     */
    uint8_t set_addr_pin(I2cAddr addr_pin);

    /**
     * @brief      get the iic address pin
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *addr_pin pointer to an iic address pin buffer
     * @return     status code
     *             - 0 success
     *             - 2 handle is NULL
     * @note       none
     */
    uint8_t get_addr_pin(I2cAddr *addr_pin);

    /**
     * @brief     initialize the chip
     * @param[in] *handle pointer to a bmp280 handle structure
     * @return    status code
     *            - 0 success
     *            - 1 iic or spi initialization failed
     *            - 2 handle is NULL
     *            - 3 linked functions is NULL
     *            - 4 id is error
     *            - 5 get nvm calibration failed
     *            - 6 read calibration failed
     * @note      none
     */
    uint8_t init(void);

    /**
     * @brief     close the chip
     * @param[in] *handle pointer to a bmp280 handle structure
     * @return    status code
     *            - 0 success
     *            - 1 iic deinit failed
     *            - 2 handle is NULL
     *            - 3 handle is not initialized
     *            - 4 power down failed
     * @note      none
     */
    uint8_t deinit(void);

    /**
     * @brief      read the temperature and pressure data
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *temperature_raw pointer to a raw temperature buffer
     * @param[out] *temperature_c pointer to a converted temperature buffer
     * @param[out] *pressure_raw pointer to a raw pressure buffer
     * @param[out] *pressure_pa pointer to a converted pressure buffer
     * @return     status code
     *             - 0 success
     *             - 1 read failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     *             - 4 compensate pressure failed
     *             - 5 read timeout
     * @note       none
     */
    uint8_t read(uint32_t *temperature_raw, float *temperature_c,
                                      uint32_t *pressure_raw, float *pressure_pa);

    /**
     * @brief      read the temperature and pressure data
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *temperature_c pointer to a converted temperature buffer
     * @param[out] *pressure_pa pointer to a converted pressure buffer
     * @return     status code
     *             - 0 success
     *             - 1 read failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     *             - 4 compensate pressure failed
     *             - 5 read timeout
     * @note       none
     */
    uint8_t read(float *temperature_c, float *pressure_pa);

    /**
     * @brief      read the temperature and pressure data
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *temperature_c pointer to a converted temperature buffer
     * @param[out] *pressure_kpa pointer to a converted pressure buffer
     * @param[out] *sea_level_pressure pointer to a converted sea level pressure buffer
     * @return     status code
     *             - 0 success
     *             - 1 read failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     *             - 4 compensate pressure failed
     *             - 5 read timeout
     * @note       none
     */
    uint8_t read(float *temperature_c, float *pressure_kpa, float *sea_level_pressure);

    /**
     * @brief      read the pressure data
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *pressure_raw pointer to a raw pressure buffer
     * @param[out] *pressure_pa pointer to a converted pressure buffer
     * @return     status code
     *             - 0 success
     *             - 1 pressure read failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     *             - 4 compensate pressure failed
     *             - 5 read timeout
     * @note       none
     */
    uint8_t read_pressure(uint32_t *pressure_raw, float *pressure_pa);

    /**
     * @brief      read the temperature data
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *temperature_raw pointer to a raw temperature buffer
     * @param[out] *temperature_c pointer to a converted temperature buffer
     * @return     status code
     *             - 0 success
     *             - 1 temperature read failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     *             - 4 compensate pressure failed
     *             - 5 read timeout
     * @note       none
     */
    uint8_t read_temperature(uint32_t *temperature_raw, float *temperature_c);

    /**
     * @brief     soft reset
     * @param[in] *handle pointer to a bmp280 handle structure
     * @return    status code
     *            - 0 success
     *            - 1 soft reset failed
     *            - 2 handle is NULL
     *            - 3 handle is not initialized
     * @note      none
     */
    uint8_t soft_reset(void);

    /**
     * @brief      get status
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *status pointer to a status buffer
     * @return     status code
     *             - 0 success
     *             - 1 get status failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     * @note       none
     */
    uint8_t get_status(uint8_t *status);

    /**
     * @brief     set temperatue oversampling
     * @param[in] *handle pointer to a bmp280 handle structure
     * @param[in] oversampling temperatue oversampling
     * @return    status code
     *            - 0 success
     *            - 1 set temperatue oversampling failed
     *            - 2 handle is NULL
     *            - 3 handle is not initialized
     * @note      none
     */
    uint8_t set_temperatue_oversampling(oversampling_t oversampling);

    /**
     * @brief      get temperatue oversampling
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *oversampling pointer to a oversampling buffer
     * @return     status code
     *             - 0 success
     *             - 1 get temperatue oversampling failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     * @note       none
     */
    uint8_t get_temperatue_oversampling(oversampling_t *oversampling);

    /**
     * @brief     set pressure oversampling
     * @param[in] *handle pointer to a bmp280 handle structure
     * @param[in] oversampling pressure oversampling
     * @return    status code
     *            - 0 success
     *            - 1 set pressure oversampling failed
     *            - 2 handle is NULL
     *            - 3 handle is not initialized
     * @note      none
     */
    uint8_t set_pressure_oversampling(oversampling_t oversampling);

    /**
     * @brief      get pressure oversampling
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *oversampling pointer to a oversampling buffer
     * @return     status code
     *             - 0 success
     *             - 1 get pressure oversampling failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     * @note       none
     */
    uint8_t get_pressure_oversampling(oversampling_t *oversampling);

    /**
     * @brief     set mode
     * @param[in] *handle pointer to a bmp280 handle structure
     * @param[in] mode chip mode
     * @return    status code
     *            - 0 success
     *            - 1 set mode failed
     *            - 2 handle is NULL
     *            - 3 handle is not initialized
     * @note      none
     */
    uint8_t set_mode(mode_t mode);

    /**
     * @brief      get mode
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *mode pointer to a mode buffer
     * @return     status code
     *             - 0 success
     *             - 1 get mode failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     * @note       none
     */
    uint8_t get_mode(mode_t *mode);

    /**
     * @brief     set standby time
     * @param[in] *handle pointer to a bmp280 handle structure
     * @param[in] standby_time standby time
     * @return    status code
     *            - 0 success
     *            - 1 set standby time failed
     *            - 2 handle is NULL
     *            - 3 handle is not initialized
     * @note      none
     */
    uint8_t set_standby_time(standby_time_t standby_time);

    /**
     * @brief      get standby time
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *standby_time pointer to a standby time buffer
     * @return     status code
     *             - 0 success
     *             - 1 get standby time failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     * @note       none
     */
    uint8_t get_standby_time(standby_time_t *standby_time);

    /**
     * @brief     set filter
     * @param[in] *handle pointer to a bmp280 handle structure
     * @param[in] filter input filter
     * @return    status code
     *            - 0 success
     *            - 1 set filter failed
     *            - 2 handle is NULL
     *            - 3 handle is not initialized
     * @note      none
     */
    uint8_t set_filter(filter_t filter);

    /**
     * @brief      get filter
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *filter pointer to a filter buffer
     * @return     status code
     *             - 0 success
     *             - 1 get filter failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     * @note       none
     */
    uint8_t get_filter(filter_t *filter);

    /**
     * @brief     set spi wire
     * @param[in] *handle pointer to a bmp280 handle structure
     * @param[in] spi spi wire
     * @return    status code
     *            - 0 success
     *            - 1 set spi wire failed
     *            - 2 handle is NULL
     *            - 3 handle is not initialized
     * @note      none
     */
    uint8_t set_spi_wire(spi_wire_t spi);

    /**
     * @brief      get spi wire
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[out] *spi pointer to a spi wire buffer
     * @return     status code
     *             - 0 success
     *             - 1 get spi wire failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     * @note       none
     */
    uint8_t get_spi_wire(spi_wire_t *spi);

    /**
     * @}
     */

    /**
     * @defgroup extern_driver bmp280 extern driver function
     * @brief    bmp280 extern driver modules
     * @ingroup  driver
     * @{
     */

    /**
     * @brief     set the chip register
     * @param[in] *handle pointer to a bmp280 handle structure
     * @param[in] reg iic register address
     * @param[in] value data written to the register
     * @return    status code
     *            - 0 success
     *            - 1 write failed
     *            - 2 handle is NULL
     *            - 3 handle is not initialized
     * @note      none
     */
    uint8_t set_reg(uint8_t reg, uint8_t value);

    /**
     * @brief      get the chip register
     * @param[in]  *handle pointer to a bmp280 handle structure
     * @param[in]  reg iic register address
     * @param[out] *value pointer to a read data buffer
     * @return     status code
     *             - 0 success
     *             - 1 read failed
     *             - 2 handle is NULL
     *             - 3 handle is not initialized
     * @note       none
     */
    uint8_t get_reg(uint8_t reg, uint8_t *value);
};

#endif
