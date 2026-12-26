#ifndef DHT11
#define DHT11

#include "main.h"

HAL_StatusTypeDef Read_data();
HAL_StatusTypeDef Wait_response();
HAL_StatusTypeDef Transmit_signal();
HAL_StatusTypeDef Delay_us(uint8_t times);
uint8_t Decode(uint8_t *temperature, uint8_t *humidity);

#endif
