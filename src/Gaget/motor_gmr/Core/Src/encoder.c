#include "encoder.h"

 int MotorSpeedA = 0;
 int MotorSpeedB = 0;
 int MotorSpeedC = 0;
 int MotorSpeedD = 0;

extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;

//int Read_Speed(TIM_HandleTypeDef *htim)
//{
//	int temp;
//	temp=(short)__HAL_TIM_GetCounter(htim);
////	__HAL_TIM_SetCounter(htim,0);
//	return temp;
//}

void GetSpeed(void)
{
   MotorSpeedA = -(short)(__HAL_TIM_GET_COUNTER(&htim4));//TIM4编码器模式获得电机A脉冲
//	if(MotorSpeedA<80&&MotorSpeedA>-80) MotorSpeedA=0;
    __HAL_TIM_SET_COUNTER(&htim4,0);//计数器清零
	
	MotorSpeedB = -(short)(__HAL_TIM_GET_COUNTER(&htim1));//TIM1编码器模式获得电机B脉冲
//		if(MotorSpeedB<80&&MotorSpeedB>-80) MotorSpeedB=0;
    __HAL_TIM_SET_COUNTER(&htim1,0);//计数器清零
		
	MotorSpeedC = (short)(__HAL_TIM_GET_COUNTER(&htim3));//TIM3编码器模式获得电机C脉冲
//		if(MotorSpeedC<80&&MotorSpeedC>-80) MotorSpeedC=0;
	__HAL_TIM_SET_COUNTER(&htim3,0);//计数器清零
	
	MotorSpeedD = (short)(__HAL_TIM_GET_COUNTER(&htim2));//TIM2编码器模式获得电机D脉冲
//    if(MotorSpeedD<80&&MotorSpeedD>-80) MotorSpeedD=0;
	__HAL_TIM_SET_COUNTER(&htim2,0);//计数器清零
}

