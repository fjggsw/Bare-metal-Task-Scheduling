#ifndef TASK
#define TASK

#include "fire.h"
#include "vibration.h"
#include "light.h"
#include "oled.h"
#include "dht11.h"
#include "stdio.h"
#include "main.h"
#include "adc.h"
#include "i2c.h"
#include "tim.h"
#include "gpio.h"

typedef enum
{
	task_mode_time, task_mode_run
} task_mode;

typedef struct
{
	HAL_StatusTypeDef (*task)();
	task_mode mode;
	uint16_t run_ms;
	uint16_t run_ms_ARR;
	uint16_t last_run_time;
	uint8_t enable;
	uint8_t run;
	uint16_t first_run_time;
} task_create;

HAL_StatusTypeDef task_add(HAL_StatusTypeDef (*task)(), uint16_t run_time, uint16_t last_run_time, task_mode mode);
HAL_StatusTypeDef task_run();
HAL_StatusTypeDef oled_task();
HAL_StatusTypeDef key_task();
HAL_StatusTypeDef led_task();
HAL_StatusTypeDef fire_task();
HAL_StatusTypeDef vibration_task();
HAL_StatusTypeDef dht11_task();

#endif
