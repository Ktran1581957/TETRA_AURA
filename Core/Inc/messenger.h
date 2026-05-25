#ifndef MESSENGER_H
#define MESSENGER_H

#include <stdint.h>

/* USER CODE BEGIN: Khai báo hàm để Thùy gọi trong file main.c */

// Hàm này dùng để đóng gói và gửi cảnh báo SOS qua Telegram
void Send_Telegram_SOS(int hr, int spo2, float lat, float lon, int pin, char* status);

// Hàm này dùng để gửi báo cáo sức khỏe định kỳ
void Send_Telegram_Report(int hr, int spo2, int pin);

#endif /* MESSENGER_H */