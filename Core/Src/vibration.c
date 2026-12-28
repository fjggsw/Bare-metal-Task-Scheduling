#include "main.h"
#include "tim.h"

uint32_t vibration_time = 0;
uint8_t vibration_seen = 0;
uint8_t phase_vib = 0;

uint8_t Vibration_Read(GPIO_TypeDef *port, uint16_t pin)
{
	return HAL_GPIO_ReadPin(port, pin) == GPIO_PIN_SET;
}

HAL_StatusTypeDef vibration_work()
{
	uint32_t now = HAL_GetTick();
	if (Vibration_Read(GPIOD, GPIO_PIN_14))
	{
		vibration_time = now;
		vibration_seen = 1;
	}
	switch (phase_vib)
	{
	case 0:
		if (now - vibration_time < 500)
		{
			return HAL_BUSY;
		}
		phase_vib = 1;
		return HAL_BUSY;
	case 1:
		vibration_seen = 0;
		phase_vib = 0;
		return HAL_OK;
	}
	return HAL_ERROR;
}
