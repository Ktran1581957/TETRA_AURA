#include "gps_parser.h"
#include <string.h>
#include <stdlib.h>

void GPS_Parse_NMEA(char* nmea_str, GPS_Data_t* data) {
    //  nhận chuỗi GPRMC từ UART. 
    //  tìm dấu phẩy thứ 1 để lấy giờ, thứ 3 và 5 để lấy tọa độ[cite: 60].
    // Lưu ý: Nhớ cộng 7 vào giờ UTC để ra giờ Việt Nam theo đúng tài liệu[cite: 61].
}