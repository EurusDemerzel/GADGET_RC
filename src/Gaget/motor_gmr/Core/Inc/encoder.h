#ifndef __ENCODER_H__
#define __ENCODER_H__
#include "stm32f4xx_hal.h"

extern  int MotorSpeedA;
extern  int MotorSpeedB;
extern  int MotorSpeedC;
extern  int MotorSpeedD;

int Read_Speed(TIM_HandleTypeDef *htim);
void GetSpeed(void);
#endif
