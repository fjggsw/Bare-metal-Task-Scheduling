#include "task.h"

extern volatile uint16_t g_tick;

volatile uint8_t key_select_event = 0;
volatile uint8_t key_up_event = 0;
volatile uint8_t key_down_event = 0;

uint8_t temp_set = 30;
uint8_t hum_set = 30;
uint8_t temp_now = 0;
uint8_t hum_now = 0;
char vibration = 0;
char fire = 0;

uint8_t phase = 0;

uint32_t vibration_time = 0;
uint8_t vibration_seen = 0;

uint16_t light_adc = 0;

uint8_t edit_select = 0;

uint8_t light_is_dark = 0;

task_create task_list[10];
static uint8_t task_count = 0;

HAL_StatusTypeDef task_add(HAL_StatusTypeDef (*task)(), uint16_t run_time,
		uint16_t first_run_time, task_mode mode)
{
	if (task_count < 10)
	{
		task_list[task_count].task = task;
		task_list[task_count].run_ms = run_time;
		task_list[task_count].run_ms_ARR = run_time;
		task_list[task_count].enable = 1;
		task_list[task_count].last_run_time = first_run_time;
		task_list[task_count].run = 0;
		task_list[task_count].mode = mode;
		task_list[task_count].first_run_time = first_run_time;
		task_count++;
		return HAL_OK;
	}
	else
	{
		return HAL_ERROR;
	}
}

HAL_StatusTypeDef task_run()
{
	for (int i = 0; i < 10; i++)
	{
		if (task_list[i].enable
				&& (g_tick - task_list[i].last_run_time >= task_list[i].run_ms)
				&& task_list[i].mode == task_mode_time)
		{
			if (task_list[i].task() == HAL_BUSY)
			{
				return HAL_BUSY;
			}
			else
			{
				task_list[i].last_run_time += task_list[i].run_ms;
				return HAL_OK;
			}
		}
		if (task_list[i].enable && task_list[i].run
				&& task_list[i].mode == task_mode_run)
		{
			task_list[i].run = 0;
			task_list[i].task();
		}
	}
	return HAL_OK;
}

HAL_StatusTypeDef oled_task()
{
	if (phase != 1)
	{
		light_adc = Light_ReadADC();
		light_is_dark = (light_adc > 2000);
		oled_show_values(temp_set, hum_set, temp_now, hum_now, vibration, fire,
				light_adc, edit_select, light_is_dark);
	}
	return HAL_OK;
}

HAL_StatusTypeDef dht11_task()
{
	phase = 1;
	HAL_StatusTypeDef status = Read_data();
	if (status == HAL_OK)
	{
		Decode(&temp_now, &hum_now);
		phase = 0;
		return HAL_OK;
	}
	else if (status == HAL_ERROR)
	{
		phase = 0;
		return HAL_ERROR;
	}
	return HAL_BUSY;
}

HAL_StatusTypeDef key_task()
{
	if (key_select_event)
	{
		key_select_event = 0;
		edit_select = !edit_select;
	}
	if (key_up_event)
	{
		key_up_event = 0;

		switch (edit_select)
		{
		case 0:
			if (temp_set < 99)
				temp_set++;
			break;

		case 1:
			if (hum_set < 99)
				hum_set++;
			break;
		}
	}

	if (key_down_event)
	{
		key_down_event = 0;

		switch (edit_select)
		{
		case 0:
			if (temp_set > 0)
				temp_set--;
			break;

		case 1:
			if (hum_set > 0)
				hum_set--;
			break;
		}
	}
	return HAL_OK;
}

HAL_StatusTypeDef led_task()
{
	if (fire || vibration)
	{
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_7, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_7, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_RESET);
	}
	if (temp_now >= temp_set && !(fire || vibration))
	{
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_7, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_RESET);
	}
	else if (!(fire || vibration))
	{
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_7, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_SET);
	}
	if ((temp_now < temp_set) && !(fire || vibration))
	{
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_RESET);
	}
	else if ((fire || vibration))
	{
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_SET);
	}
	return HAL_OK;
}

HAL_StatusTypeDef fire_task()
{
	fire = Flame_Read(GPIOD, GPIO_PIN_13);
	return HAL_OK;
}

HAL_StatusTypeDef vibration_task()
{
	if (Vibration_Read(GPIOD, GPIO_PIN_14))
	{
		vibration_seen = 1;
	}
	else
	{
		vibration_seen = 0;
	}
	vibration = vibration_seen;
	return HAL_OK;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	static uint32_t key_select_time = 0;
	static uint32_t key_up_time = 0;
	static uint32_t key_down_time = 0;
	uint32_t now = HAL_GetTick();

	if (GPIO_Pin == GPIO_PIN_9 && now - key_select_time >= 200)
	{
		key_select_event = 1;
		key_select_time = now;
	}
	else if (GPIO_Pin == GPIO_PIN_8 && now - key_up_time >= 200)
	{
		key_up_event = 1;
		key_up_time = now;
	}
	else if (GPIO_Pin == GPIO_PIN_10 && now - key_down_time >= 200)
	{
		key_down_event = 1;
		key_down_time = now;
	}
}
