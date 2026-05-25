#ifndef __A7680_DRIVER_H__
#define __A7680_DRIVER_H__

#include "stm32f1xx_hal.h" // Thư viện HAL gốc của STM32 để nhận diện các hàm UART
#include <string.h>
#include <stdio.h>

// Định nghĩa hàm Khởi tạo module (Cấu hình chế độ Text mode cho SMS)
uint8_t A7680_Init(void);

// Định nghĩa hàm Gửi tin nhắn SMS cứu hộ (Truyền vào số điện thoại và nội dung tin nhắn)
void A7680_Send_Emergency_SMS(char* phone_number, char* message_content);

// Định nghĩa hàm Thực hiện cuộc gọi khẩn cấp (Truyền vào số điện thoại người thân)
void A7680_Make_Emergency_Call(char* phone_number);
#endif /* __A7680_DRIVER_H__ */