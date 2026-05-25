#ifndef GPS_PARSER_H
#define GPS_PARSER_H

#include <stdint.h>

typedef struct {
    float latitude;   // Vĩ độ [cite: 16]
    float longitude;  // Kinh độ [cite: 16]
    char time[10];    // Giờ đã cộng 7 (UTC+7) [cite: 3, 61]
    char date[10];    // Ngày tháng năm [cite: 8, 57]
} GPS_Data_t;

// Hàm xử lý dữ liệu thô từ GPS
void GPS_Parse_NMEA(char* nmea_str, GPS_Data_t* data);

#endif