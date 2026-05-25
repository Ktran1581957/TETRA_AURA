/*
 * max30102_for_stm32_hal.h
 * Thư viện đầy đủ cho cảm biến nhịp tim và SpO2 
 */

#ifndef MAX30102_FOR_STM32_HAL_H
#define MAX30102_FOR_STM32_HAL_H

#include "main.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

// --- ĐỊNH NGHĨA THANH GHI ( không cần sửa phần này) ---
#define MAX30102_I2C_ADDR 0x57 << 1 
#define MAX30102_I2C_TIMEOUT 1000

#define MAX30102_INTERRUPT_STATUS_1 0x00
#define MAX30102_FIFO_WR_PTR 0x04
#define MAX30102_FIFO_RD_PTR 0x06
#define MAX30102_FIFO_DATA 0x07
#define MAX30102_MODE_CONFIG 0x09
#define MAX30102_SPO2_CONFIG 0x0a
#define MAX30102_LED_IR_PA1 0x0c
#define MAX30102_LED_RED_PA2 0x0d
#define MAX30102_DIE_TEMP_CONFIG 0x21

// --- CÁC KIỂU DỮ LIỆU CẤU HÌNH (Enums) ---

// Chế độ đo
typedef enum {
    max30102_heart_rate = 0x02,
    max30102_spo2 = 0x03,       // Chế độ chính cho đồ án
    max30102_multi_led = 0x07
} max30102_mode_t;

// Số mẫu lấy trung bình (Lọc nhiễu)
typedef enum {
    max30102_smp_ave_1, max30102_smp_ave_2, max30102_smp_ave_4,
    max30102_smp_ave_8, max30102_smp_ave_16, max30102_smp_ave_32
} max30102_smp_ave_t;

// Tốc độ lấy mẫu (Hz)
typedef enum {
    max30102_sr_50, max30102_sr_100, max30102_sr_200, max30102_sr_400,
    max30102_sr_800, max30102_sr_1000, max30102_sr_1600, max30102_sr_3200
} max30102_sr_t;

// Độ rộng xung LED
typedef enum {
    max30102_pw_15_bit, max30102_pw_16_bit, max30102_pw_17_bit, max30102_pw_18_bit
} max30102_led_pw_t;

// --- CẤU TRÚC QUẢN LÝ CẢM BIẾN ---
typedef struct {
    I2C_HandleTypeDef *_ui2c;
    uint32_t _ir_samples[32];  // Mảng chứa dữ liệu LED hồng ngoại
    uint32_t _red_samples[32]; // Mảng chứa dữ liệu LED đỏ
    uint8_t _interrupt_flag;
} max30102_t;

/* --- CÁC HÀM THỰC THI ( CẦN BIẾT) --- */

// 1. Nhóm Khởi tạo & Cơ bản
void max30102_init(max30102_t *obj, I2C_HandleTypeDef *hi2c);
void max30102_reset(max30102_t *obj);
void max30102_shutdown(max30102_t *obj, uint8_t shdn); // Chế độ ngủ tiết kiệm pin

// 2. Nhóm Cấu hình chi tiết (Dùng để tối ưu độ chính xác)
void max30102_set_mode(max30102_t *obj, max30102_mode_t mode);
void max30102_set_sampling_rate(max30102_t *obj, max30102_sr_t sr);
void max30102_set_led_pulse_width(max30102_t *obj, max30102_led_pw_t pw);
void max30102_set_fifo_config(max30102_t *obj, max30102_smp_ave_t smp_ave, uint8_t roll_over_en, uint8_t fifo_a_full);

// 3. Nhóm Điều khiển LED (Chỉnh độ sáng để xuyên thấu da tốt hơn)
void max30102_set_led_current_1(max30102_t *obj, float ma);
void max30102_set_led_current_2(max30102_t *obj, float ma);

// 4. Nhóm Xử lý Dữ liệu (Quan trọng nhất)
void max30102_read_fifo(max30102_t *obj);  // Gọi hàm này để lấy dữ liệu nhịp tim/SpO2 thô
void max30102_clear_fifo(max30102_t *obj); // Xóa bộ đệm khi cần đo lại từ đầu
void max30102_read_temp(max30102_t *obj, int8_t *temp_int, uint8_t *temp_frac); // Đọc nhiệt độ chip

// 5. Nhóm Ngắt (Dùng nếu Thùy muốn tối ưu tốc độ xử lý)
void max30102_interrupt_handler(max30102_t *obj);
uint8_t max30102_has_interrupt(max30102_t *obj);

#endif /* MAX30102_FOR_STM32_HAL_H */