#include "tim.h"
#include "gpio.h"

uint8_t buf[40];
uint8_t bit;

HAL_StatusTypeDef Delay_us(uint8_t times)
{
	static uint8_t phase_Delay_us = 0;
	static uint16_t current_time_us;
	switch (phase_Delay_us)
	{
	case 0:
		current_time_us = __HAL_TIM_GET_COUNTER(&htim1);
		phase_Delay_us = 1;
		return HAL_BUSY;

	case 1:
		if ((uint16_t) ((uint16_t) __HAL_TIM_GET_COUNTER(&htim1)
				- (uint16_t) current_time_us) < times)
		{
			return HAL_BUSY;
		}
		phase_Delay_us = 0;
		return HAL_OK;

	default:
		phase_Delay_us = 0;
		return HAL_ERROR;
	}
	return HAL_ERROR;
}

HAL_StatusTypeDef Transmit_signal()
{
	static uint8_t phase_Transmit_sigal = 0;
	static uint32_t current_time_ms;
	switch (phase_Transmit_sigal)
	{
	case 0:
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_RESET);
		current_time_ms = HAL_GetTick();
		phase_Transmit_sigal = 1;
		return HAL_BUSY;

	case 1:
		if (HAL_GetTick() - current_time_ms < 20)
		{
			return HAL_BUSY;
		}
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_SET);
		phase_Transmit_sigal = 2;
		return HAL_BUSY;

	case 2:
		if (Delay_us(30) == HAL_OK)
		{
			phase_Transmit_sigal = 0;
			return HAL_OK;
		}
		return HAL_BUSY;

	default:
		phase_Transmit_sigal = 0;
		return HAL_ERROR;
	}
	return HAL_ERROR;
}

HAL_StatusTypeDef Wait_response()
{
	static uint8_t phase_Wait_response = 0;
	static uint16_t current_time_response;

	switch (phase_Wait_response)
	{
	case 0:
		current_time_response = (uint16_t) __HAL_TIM_GET_COUNTER(&htim1);
		phase_Wait_response = 1;
		return HAL_BUSY;

	case 1:
		if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_7) == GPIO_PIN_RESET)
		{
			current_time_response = (uint16_t) __HAL_TIM_GET_COUNTER(&htim1);
			phase_Wait_response = 2;
		}
		else if ((uint16_t) ((uint16_t) __HAL_TIM_GET_COUNTER(&htim1)
				- current_time_response) > 120)
		{
			phase_Wait_response = 0;
			return HAL_ERROR;
		}
		return HAL_BUSY;

	case 2:
		if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_7) == GPIO_PIN_SET)
		{
			current_time_response = (uint16_t) __HAL_TIM_GET_COUNTER(&htim1);
			phase_Wait_response = 3;
		}
		else if ((uint16_t) ((uint16_t) __HAL_TIM_GET_COUNTER(&htim1)
				- current_time_response) > 120)
		{
			phase_Wait_response = 0;
			return HAL_ERROR;
		}
		return HAL_BUSY;

	case 3:
		if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_7) == GPIO_PIN_RESET)
		{
			phase_Wait_response = 0;
			return HAL_OK;
		}
		else if ((uint16_t) ((uint16_t) __HAL_TIM_GET_COUNTER(&htim1)
				- current_time_response) > 120)
		{
			phase_Wait_response = 0;
			return HAL_ERROR;
		}
		return HAL_BUSY;

	default:
		phase_Wait_response = 0;
		return HAL_ERROR;
	}
	return HAL_ERROR;
}

HAL_StatusTypeDef Read_data()
{
	static uint8_t phase_Read_data = 0;
	static uint8_t phase_Read_data_bit = 0;
	static uint16_t current_time_Read_data;
	static uint16_t TIM;
	static uint8_t i = 0;
	static HAL_StatusTypeDef state;
	if (i == 40)
	{
		i = 0;
		phase_Read_data = 0;
		return HAL_OK;
	}
	switch (phase_Read_data)
	{
	case 0:
		state = Transmit_signal();
		if (state == HAL_BUSY)
		{
			return HAL_BUSY;
		}
		if (state == HAL_ERROR)
		{
			phase_Read_data = 0;
			return HAL_ERROR;
		}
		phase_Read_data = 1;
		return HAL_BUSY;

	case 1:
		state = Wait_response();
		if (state == HAL_BUSY)
		{
			return HAL_BUSY;
		}
		if (state == HAL_ERROR)
		{
			phase_Read_data = 0;
			return HAL_ERROR;
		}
		phase_Read_data = 2;
		return HAL_BUSY;

	case 2:
		switch (phase_Read_data_bit)
		{
		case 0:
			if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_7) == GPIO_PIN_SET)
			{
				current_time_Read_data = (uint16_t) __HAL_TIM_GET_COUNTER(
						&htim1);
				phase_Read_data_bit = 1;
				return HAL_BUSY;
			}
			return HAL_BUSY;

		case 1:
			if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_7) == GPIO_PIN_SET)
			{
				phase_Read_data_bit = 1;
				return HAL_BUSY;
			}

		case 2:
			TIM = (uint16_t) ((uint16_t) __HAL_TIM_GET_COUNTER(&htim1)
					- current_time_Read_data);
			if (TIM < 40)
			{
				bit = 0;
				phase_Read_data_bit = 0;
				buf[i] = bit;
				i++;
				return HAL_BUSY;
			}
			else
			{
				bit = 1;
				phase_Read_data_bit = 0;
				buf[i] = bit;
				i++;
				return HAL_BUSY;
			}

		default:
			phase_Read_data_bit = 0;
			return HAL_ERROR;
		}

	default:
		phase_Read_data = 0;
		return HAL_ERROR;
	}
}

uint8_t Decode(uint8_t *temperature, uint8_t *humidity)
{
    uint8_t data[5] = {0};

    for (uint8_t i = 0; i < 40; i++) {
        data[i / 8] = (data[i / 8] << 1) | buf[i];
    }

    if ((uint8_t)(data[0] + data[1] + data[2] + data[3]) != data[4])
        return 0;

    *humidity = data[0];
    *temperature = data[2];
    return 1;
}
