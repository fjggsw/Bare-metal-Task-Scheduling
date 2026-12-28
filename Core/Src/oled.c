#include "i2c.h"
#include "oled.h"
#include "stdio.h"
#include "dma.h"
#include "string.h"

#define OLED_ADDR                       0x78

#define Display_off                     0xAE
#define Clock_divide                    0xD5
#define Multiplex_ratio                 0xA8
#define Offset                          0xD3
#define Start_line                      0x40
#define Segment_re_map                  0xA1
#define Com_scan_direction              0xC8
#define Com_hardware_configuration      0xDA
#define Contrast_control                0x81
#define Pre_chargr_period               0xD9
#define Deselect_level                  0xDB
#define Entire_display_on               0xA4
#define Display_color                   0xA6
#define Charge_pump                     0x8D
#define Display_on                      0xAF

#define Clock_divide_data               0x80
#define Multiplex_ratio_data            0x3F
#define Offset_data                     0x00
#define Com_hardware_configuration_data 0x12
#define Contrast_control_data           0xCF
#define Pre_chargr_period_data          0xF1
#define Deselect_level_data             0x30
#define Charge_pump_data                0x14

static uint8_t oled_show[8][128];
static volatile uint8_t dma_busy = 0;

static const uint8_t Font5x7[38][5] =
{
{ 0x3E, 0x51, 0x49, 0x45, 0x3E },
{ 0x00, 0x42, 0x7F, 0x40, 0x00 },
{ 0x42, 0x61, 0x51, 0x49, 0x46 },
{ 0x21, 0x41, 0x45, 0x4B, 0x31 },
{ 0x18, 0x14, 0x12, 0x7F, 0x10 },
{ 0x27, 0x45, 0x45, 0x45, 0x39 },
{ 0x3C, 0x4A, 0x49, 0x49, 0x30 },
{ 0x01, 0x71, 0x09, 0x05, 0x03 },
{ 0x36, 0x49, 0x49, 0x49, 0x36 },
{ 0x06, 0x49, 0x49, 0x29, 0x1E },

{ 0x7E, 0x11, 0x11, 0x11, 0x7E },
{ 0x7F, 0x49, 0x49, 0x49, 0x36 },
{ 0x3E, 0x41, 0x41, 0x41, 0x22 },
{ 0x7F, 0x41, 0x41, 0x22, 0x1C },
{ 0x7F, 0x49, 0x49, 0x49, 0x41 },
{ 0x7F, 0x09, 0x09, 0x09, 0x01 },
{ 0x3E, 0x41, 0x49, 0x49, 0x7A },
{ 0x7F, 0x08, 0x08, 0x08, 0x7F },
{ 0x00, 0x41, 0x7F, 0x41, 0x00 },
{ 0x20, 0x40, 0x41, 0x3F, 0x01 },
{ 0x7F, 0x08, 0x14, 0x22, 0x41 },
{ 0x7F, 0x40, 0x40, 0x40, 0x40 },
{ 0x7F, 0x02, 0x0C, 0x02, 0x7F },
{ 0x7F, 0x04, 0x08, 0x10, 0x7F },
{ 0x3E, 0x41, 0x41, 0x41, 0x3E },
{ 0x7F, 0x09, 0x09, 0x09, 0x06 },
{ 0x3E, 0x41, 0x51, 0x21, 0x5E },
{ 0x7F, 0x09, 0x19, 0x29, 0x46 },
{ 0x46, 0x49, 0x49, 0x49, 0x31 },
{ 0x01, 0x01, 0x7F, 0x01, 0x01 },
{ 0x3F, 0x40, 0x40, 0x40, 0x3F },
{ 0x1F, 0x20, 0x40, 0x20, 0x1F },
{ 0x3F, 0x40, 0x38, 0x40, 0x3F },
{ 0x63, 0x14, 0x08, 0x14, 0x63 },
{ 0x07, 0x08, 0x70, 0x08, 0x07 },
{ 0x61, 0x51, 0x49, 0x45, 0x43 },
{ 0x00, 0x36, 0x36, 0x00, 0x00 },
{ 0x63, 0x13, 0x08, 0x64, 0x63 }, };

static void reg_write(uint8_t cmd)
{
	HAL_I2C_Mem_Write(&hi2c1, OLED_ADDR, 0x00, I2C_MEMADD_SIZE_8BIT, &cmd, 1,
			100);
}

static void oled_dma_refresh(void)
{
	dma_busy = 1;
	HAL_I2C_Mem_Write_DMA(&hi2c1, OLED_ADDR, 0x40, I2C_MEMADD_SIZE_8BIT,
			(uint8_t*)oled_show, sizeof(oled_show));
}

HAL_StatusTypeDef oled_clear()
{
	memset(oled_show, 0x00, sizeof(oled_show));
	HAL_I2C_Mem_Write(&hi2c1, OLED_ADDR, 0x40, I2C_MEMADD_SIZE_8BIT,
			(uint8_t*)oled_show, sizeof(oled_show), 100);
	return HAL_OK;
}

void oled_init()
{

	reg_write(Display_off);

	reg_write(Clock_divide);
	reg_write(Clock_divide_data);

	reg_write(Multiplex_ratio);
	reg_write(Multiplex_ratio_data);

	reg_write(Offset);
	reg_write(Offset_data);

	reg_write(Start_line);

	reg_write(Segment_re_map);

	reg_write(Com_scan_direction);

	reg_write(Com_hardware_configuration);
	reg_write(Com_hardware_configuration_data);

	reg_write(Contrast_control);
	reg_write(Contrast_control_data);

	reg_write(Pre_chargr_period);
	reg_write(Pre_chargr_period_data);

	reg_write(Deselect_level);
	reg_write(Deselect_level_data);

	reg_write(Entire_display_on);

	reg_write(Display_color);

	reg_write(0x20);
	reg_write(0x00);
	reg_write(0x21);
	reg_write(0x00);
	reg_write(0x7F);
	reg_write(0x22);
	reg_write(0x00);
	reg_write(0x07);

	oled_clear();

	reg_write(Charge_pump);
	reg_write(Charge_pump_data);

	reg_write(Display_on);

}

void oled_show_char(uint8_t page, uint8_t x, char ch)
{
	if (page > 7 || x > 122)
	{
		return;
	}
	if (ch >= 'a' && ch <= 'z')
	{
		ch = ch - 'a' + 'A';
	}
	if (ch == ' ')
	{
		for (int i = 0; i < 6; i++)
		{
			oled_show[page][x + i] = 0;
		}
		return;
	}
	uint8_t index;
	if (ch >= '0' && ch <= '9')
	{
		index = ch - '0';
	}
	else if (ch >= 'A' && ch <= 'Z')
	{
		index = 10 + ch - 'A';
	}
	else if (ch == ':')
	{
		index = 36;
	}
	else if (ch == '%')
	{
		index = 37;
	}
	else
	{
		return;
	}
	for (int i = 0; i < 5; i++)
	{
		oled_show[page][x + i] = Font5x7[index][i];
	}
	oled_show[page][x + 5] = (0x00);
}

void oled_show_string(uint8_t page, uint8_t x, const char *str)
{
	while (*str && page < 8)
	{
		if (x > 122)
		{
			x = 0;
			page++;
			continue;
		}
		oled_show_char(page, x, *str++);
		x += 6;
	}
}

void oled_show_values(uint8_t temp_set, uint8_t hum_set, uint8_t temp_now,
		uint8_t hum_now, uint8_t vibration, uint8_t fire, uint16_t light_adc,
		uint8_t edit_select, uint8_t light_is_dark)
{
	if (dma_busy)
	{
		return;
	}
	memset(oled_show, 0, sizeof(oled_show));
	char line[26];
	snprintf(line, sizeof(line), "LIGHT:%4u    %s", (unsigned) light_adc,
			light_is_dark ? "DARK" : "LIGHT");
	oled_show_string(0, 0, line);
	snprintf(line, sizeof(line), "SET T:%02uC %c   H:%02u%% %c",
			(unsigned) temp_set, edit_select == 0 ? 'Y' : 'N',
			(unsigned) hum_set, edit_select == 1 ? 'Y' : 'N');
	oled_show_string(2, 0, line);
	snprintf(line, sizeof(line), "NOW T:%02uC     H:%02u%%",
			(unsigned) temp_now, (unsigned) hum_now);
	oled_show_string(4, 0, line);
	snprintf(line, sizeof(line), "FIRE:%s        VIB:%s", fire ? "Y" : "N",
			vibration ? "Y" : "N");
	oled_show_string(6, 0, line);
	oled_dma_refresh();
}

void HAL_I2C_MemTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	if (hi2c->Instance == I2C1)
	{
		dma_busy = 0;
	}
}
