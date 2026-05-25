#include "messenger.h"
#include <stdio.h>

// Hàm gửi SOS khớp kịch bản 1 [cite: 5, 6, 7]
void Send_Telegram_SOS(int hr, int spo2, int pin, char* status, char* time) {
    char message[512]; 
    
    // Sử dụng chuỗi UTF-8 để giữ Icon [cite: 5, 11, 13]
    sprintf(message, 
        "🚨 🆘 **[TETRA AURA - CANH BAO KHAN CAP]** 🆘 🚨\n\n"
        "🔴 **PHAT HIEN: TE NGA / SOS**\n"
        "👤 **Nguoi dung:** Nguyen Van A\n" // Có thể thay bằng biến tên người dùng [cite: 7]
        "⏰ **Thoi gian:** %s\n" // Lấy từ GPS UTC+7 [cite: 3, 61]
        "-----------------------------------------\n"
        "📊 **CHI SO SINH TON:**\n"
        "💓 **Nhip tim:** %d BPM | 🩸 **SpO2:** %d %%\n"
        "🔋 **Muc Pin:** %d%% %s\n" // Thêm icon cảnh báo nếu pin < 20% [cite: 12]
        "🏃 **Trang thai:** %s\n" // Đang nằm im hoặc di chuyển [cite: 13, 24]
        "-----------------------------------------\n"
        "📍 **VI TRI HIEN TAI:**\n"
        "http://maps.google.com/maps?q=%f,%f", // Link Google Maps từ tọa độ thực [cite: 16]
        time, hr, spo2, pin, (pin < 20 ? "⚠️" : ""), status);

    // Gọi hàm gửi UART của ở đây
}