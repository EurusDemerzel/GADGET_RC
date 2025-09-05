#ifndef __VOFA_H__
#define __VOFA_H__

#include "stm32f4xx_hal.h"
#include <stdio.h>
#include <string.h>

extern uint8_t RxBuffer[1];//??????
extern uint16_t RxLine;//????
extern uint8_t DataBuff[200];//????
extern TIM_HandleTypeDef htim2;

void USART_PID_Adjust(uint8_t Motor_n);
float Get_Data(void);
extern float Kp,Ki,Position_Kp,Position_Ki,Position_Kd,yawKp,yawKi,yawKd,x1,y1,SpeedTargetC;
extern int stoptag;

#endif
