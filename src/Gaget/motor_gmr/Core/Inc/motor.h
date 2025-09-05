#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f4xx_hal.h"
#include "pid.h"

void Load(int moto1,int moto2,int moto3,int moto4);			//16800
extern PID_t pid[4];

void MOTOR_Init(void);
void speed_move(int Vx,int Vy,int Vz);		
int Yawpid(int yaw,int Targetyaw);
int Speedpid(PID_t *pid,int Speed,int Target);
int Speedpid_A(int Speed,int Target);
int Speedpid_B(int Speed,int Target);
int Speedpid_C(int Speed,int Target);
int Speedpid_D(int Speed,int Target);
float My_Sqrt(float num1,float num2);
void My_Cascade_PID(float now_x,float now_y,float target_x, float target_y,float angle_z);
extern float SpeedTargetA;
extern float SpeedTargetB;
extern float SpeedTargetC;
extern float SpeedTargetD;
extern float CurrentPwmA,CurrentPwmB,CurrentPwmC,CurrentPwmD,targetyaw;
extern float now_y,now_x, x1 , y1 ;


#endif
