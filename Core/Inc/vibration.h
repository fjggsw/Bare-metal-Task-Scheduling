#ifndef VIBRATION
#define VIBRATION

#include "main.h"

uint8_t Vibration_Read(GPIO_TypeDef *port, uint16_t pin);
HAL_StatusTypeDef vibration_work();

#endif
