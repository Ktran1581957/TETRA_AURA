#include "A7680_Driver.h"

// Gọi biến cấu hình cổng UART từ file usart.c của hệ thống
// Lưu ý: Nếu Nam và Minh chốt cắm vào cổng UART1 thì sửa thành huart1, UART3 sửa thành huart3
extern UART_HandleTypeDef huart2; 

// Bộ đệm dùng để hứng dữ liệu phản hồi từ module 4G về STM32
char rx_buffer[100]; 

/**
  * @brief  Khởi tạo module 4G A7680C (Có bẫy lỗi phản hồi OK)
  * @retval 1: Khởi tạo thành công | 0: Thất bại (Lỗi phần cứng/mất kết nối)
  */
uint8_t A7680_Init(void) {
    uint32_t timeout = HAL_GetTick();
    
    // TẦNG 1: Đồng bộ Baudrate và kiểm tra sự sống của module
    while(1) {
        // Gửi lệnh AT kiểm tra kết nối
        HAL_UART_Transmit(&huart2, (uint8_t*)"AT\r\n", 4, 100);
        
        // Xóa trống bộ đệm trước khi nhận phản hồi mới
        memset(rx_buffer, 0, sizeof(rx_buffer));
        
        // Chờ dữ liệu trả về từ module qua UART trong vòng 500ms
        HAL_UART_Receive(&huart2, (uint8_t*)rx_buffer, sizeof(rx_buffer), 500);
        
        // Nếu tìm thấy chuỗi "OK" -> Module đã thức tỉnh và nhận đúng Baudrate
        if(strstr(rx_buffer, "OK") != NULL) {
            break; 
        }
        
        // Bẫy lỗi: Quá 5 giây (5000ms) module im lặng -> Báo tử phần cứng để hệ thống xử lý lỗi
        if(HAL_GetTick() - timeout > 5000) {
            return 0; 
        }
    }
    
    // TẦNG 2: Cấu hình đưa module về chế độ hiển thị tin nhắn dạng chữ (Text Mode)
    timeout = HAL_GetTick(); // Reset lại thời gian chờ
    while(1) {
        HAL_UART_Transmit(&huart2, (uint8_t*)"AT+CMGF=1\r\n", 11, 100);
        
        memset(rx_buffer, 0, sizeof(rx_buffer));
        HAL_UART_Receive(&huart2, (uint8_t*)rx_buffer, sizeof(rx_buffer), 500);
        
        // Nếu chuyển sang Text Mode thành công, module sẽ trả về OK
        if(strstr(rx_buffer, "OK") != NULL) {
            break; 
        }
        
        // Quá 3 giây không cấu hình được Text Mode -> Báo lỗi
        if(HAL_GetTick() - timeout > 3000) {
            return 0; 
        }
    }
    
    return 1; // Hệ thống thông suốt, sẵn sàng cứu hộ
}

/**
  * @brief  Hàm đóng gói và gửi SMS khẩn cấp chứa tọa độ và sinh hiệu
  * @param  phone_number: Số điện thoại người thân nhận tin (Ví dụ: "0123456789")
  * @param  message_content: Nội dung tin nhắn cứu hộ
  */
void A7680_Send_Emergency_SMS(char* phone_number, char* message_content) {
    char cmd[50];
    
    // Bước 1: Gửi lệnh mở phiên nhắn tin AT+CMGS="Số_Điện_Thoại"
    sprintf(cmd, "AT+CMGS=\"%s\"\r\n", phone_number);
    HAL_UART_Transmit(&huart2, (uint8_t*)cmd, strlen(cmd), 100);
    
    // Đợi 500ms bằng mạch nhận để module trả về ký tự '>' cho phép viết nội dung công khai
    memset(rx_buffer, 0, sizeof(rx_buffer));
    HAL_UART_Receive(&huart2, (uint8_t*)rx_buffer, sizeof(rx_buffer), 500);
    
    // Bước 2: Bắn nội dung văn bản cứu hộ sang module
    HAL_UART_Transmit(&huart2, (uint8_t*)message_content, strlen(message_content), 1000);
    HAL_Delay(100);
    
    // Bước 3: Gửi mã ASCII của tổ hợp phím Ctrl+Z (0x1A) để phát lệnh BẮN tin đi khẩn cấp
    uint8_t ctrl_z = 0x1A;
    HAL_UART_Transmit(&huart2, &ctrl_z, 1, 100);
    
    // Chờ 3 giây để module hoàn tất truyền tin lên trạm viễn thông
    HAL_Delay(3000); 
}

/**
  * @brief  Hàm thực hiện cuộc gọi khẩn cấp đến số người thân
  * @param  phone_number: Số điện thoại cần gọi (Ví dụ: "0123456789")
  */
void A7680_Make_Emergency_Call(char* phone_number) {
    char cmd[30];
    
    // Cú pháp gọi thoại bắt buộc phải có dấu chấm phẩy ';' ở cuối chuỗi số điện thoại
    sprintf(cmd, "ATD%s;\r\n", phone_number);
    
    // Bắn lệnh qua UART, module nhận được sẽ ngay lập tức kết nối cuộc gọi
    HAL_UART_Transmit(&huart2, (uint8_t*)cmd, strlen(cmd), 100);
}