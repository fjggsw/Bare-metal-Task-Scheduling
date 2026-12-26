#ifndef OLED
#define OLED

#include "main.h"

void oled_clear();
void oled_init();
void oled_write_data(uint8_t dat);
void oled_show_string(uint8_t page, uint8_t x, const char *str);
void oled_show_char(uint8_t page, uint8_t x, char ch);
void oled_show_values(uint8_t temp_set, uint8_t hum_set, uint8_t temp_now,
		uint8_t hum_now, uint8_t vibration, uint8_t fire, uint16_t light_adc,
		uint8_t edit_select, uint8_t light_is_dark);

#endif
