#include "max30102_for_stm32_hal.h"
#include <stdio.h>

// Sửa lại địa chỉ để  không bị lỗi kết nối
#define MAX30102_ADDR (0x57 << 1) 

void max30102_init(max30102_t *obj, I2C_HandleTypeDef *hi2c)
{
    obj->_ui2c = hi2c;
    obj->_interrupt_flag = 0;
    // Khởi tạo mảng dữ liệu về 0
    memset(obj->_ir_samples, 0, sizeof(obj->_ir_samples));
    memset(obj->_red_samples, 0, sizeof(obj->_red_samples));
}

void max30102_write(max30102_t *obj, uint8_t reg, uint8_t *buf, uint16_t buflen)
{
    // Cấp phát bộ nhớ động để ghép địa chỉ thanh ghi và dữ liệu
    uint8_t *payload = (uint8_t *)malloc((buflen + 1) * sizeof(uint8_t));
    payload[0] = reg;
    if (buf != NULL && buflen != 0)
        memcpy(&payload[1], buf, buflen);
    
    // Giao tiếp qua I2C của STM32
    HAL_I2C_Master_Transmit(obj->_ui2c, MAX30102_ADDR, payload, buflen + 1, MAX30102_I2C_TIMEOUT);
    free(payload);
}

void max30102_read(max30102_t *obj, uint8_t reg, uint8_t *buf, uint16_t buflen)
{
    // Gửi địa chỉ thanh ghi muốn đọc trước, sau đó mới nhận dữ liệu
    HAL_I2C_Master_Transmit(obj->_ui2c, MAX30102_ADDR, &reg, 1, MAX30102_I2C_TIMEOUT);
    HAL_I2C_Master_Receive(obj->_ui2c, MAX30102_ADDR, buf, buflen, MAX30102_I2C_TIMEOUT);
}

void max30102_read_fifo(max30102_t *obj)
{
    uint8_t wr_ptr = 0, rd_ptr = 0;
    max30102_read(obj, MAX30102_FIFO_WR_PTR, &wr_ptr, 1);
    max30102_read(obj, MAX30102_FIFO_RD_PTR, &rd_ptr, 1);

    int8_t num_samples = (int8_t)wr_ptr - (int8_t)rd_ptr;
    if (num_samples < 1) num_samples += 32; 

    for (int8_t i = 0; i < num_samples; i++)
    {
        uint8_t sample[6];
        max30102_read(obj, MAX30102_FIFO_DATA, sample, 6);
        
        // Công thức ghép byte chuẩn của MAX30102 (Dữ liệu 18-bit)
        uint32_t ir = ((uint32_t)(sample[0] << 16) | (uint32_t)(sample[1] << 8) | (uint32_t)sample[2]) & 0x3FFFF;
        uint32_t red = ((uint32_t)(sample[3] << 16) | (uint32_t)(sample[4] << 8) | (uint32_t)sample[5]) & 0x3FFFF;
        
        obj->_ir_samples[i] = ir;
        obj->_red_samples[i] = red;
    }
}