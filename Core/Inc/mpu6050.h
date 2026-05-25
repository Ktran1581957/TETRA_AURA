/*
 * mpu6050.h
 * Thư viện điều khiển cảm biến gia tốc và góc quay cho dự án TETRA AURA
 */

#ifndef INC_GY521_H_
#define INC_GY521_H_

#include <stdint.h>
#include "i2c.h" // Thư viện giao tiếp I2C của STM32

// 1. Cấu trúc chứa toàn bộ dữ liệu cảm biến (Data Box)
typedef struct
{
    // Dữ liệu gia tốc thô (Raw)
    int16_t Accel_X_RAW;
    int16_t Accel_Y_RAW;
    int16_t Accel_Z_RAW;
    
    // Dữ liệu gia tốc đã quy đổi sang đơn vị g (Dùng để nhận diện TÉ NGÃ)
    double Ax; 
    double Ay;
    double Az;

    // Dữ liệu tốc độ góc thô (Raw)
    int16_t Gyro_X_RAW;
    int16_t Gyro_Y_RAW;
    int16_t Gyro_Z_RAW;
    
    // Dữ liệu tốc độ góc thực tế (Dùng để nhận diện TRẠNG THÁI DI CHUYỂN)
    double Gx;
    double Gy;
    double Gz;

    float Temperature; // Nhiệt độ môi trường

    // Góc nghiêng sau khi đã qua bộ lọc Kalman (Độ chính xác cao nhất)
    double KalmanAngleX;
    double KalmanAngleY;
} MPU6050_t;

// 2. Cấu trúc bộ lọc Kalman (Xử lý nhiễu)
typedef struct
{
    double Q_angle;
    double Q_bias;
    double R_measure;
    double angle;
    double bias;
    double P[2][2];
} Kalman_t;

/* --- CÁC HÀM CẦN SỬ DỤNG --- */

// Hàm khởi tạo cảm biến (Gọi 1 lần duy nhất trong hàm main)
// Trả về 0 nếu thành công
uint8_t MPU6050_Init(I2C_HandleTypeDef *I2Cx);

// Hàm chỉ đọc dữ liệu Gia tốc (Ax, Ay, Az)
void MPU6050_Read_Accel(I2C_HandleTypeDef *I2Cx, MPU6050_t *DataStruct);

// Hàm chỉ đọc dữ liệu Góc quay (Gx, Gy, Gz)
void MPU6050_Read_Gyro(I2C_HandleTypeDef *I2Cx, MPU6050_t *DataStruct);

// Hàm chỉ đọc Nhiệt độ
void MPU6050_Read_Temp(I2C_HandleTypeDef *I2Cx, MPU6050_t *DataStruct);

// HÀM QUAN TRỌNG NHẤT: Đọc tất cả các thông số cùng một lúc
// Thùy nên gọi hàm này trong vòng lặp while(1) để cập nhật dữ liệu liên tục
void MPU6050_Read_All(I2C_HandleTypeDef *I2Cx, MPU6050_t *DataStruct);

// Hàm tính toán góc nghiêng sau lọc Kalman
double Kalman_getAngle(Kalman_t *Kalman, double newAngle, double newRate, double dt);

#endif /* INC_GY521_H_ */