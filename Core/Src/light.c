#include "light.h"
#include "adc.h"

uint8_t Light_IsBright(void)
{
	return HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_12) == GPIO_PIN_RESET;
}

uint16_t Light_ReadADC(void)
{
	uint16_t value = 0;

	if (HAL_ADC_Start(&hadc1) == HAL_OK)
	{
		if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
		{
			value = (uint16_t) HAL_ADC_GetValue(&hadc1);
		}
		HAL_ADC_Stop(&hadc1);
	}

	return value;
}

