#include "pid.h"


void pidInit(PID_t *pid)
{	  pid->x1 = 0.0f;
    pid->y1 = 0.0f;
	  pid->now_y = 0.0f;
    pid->now_x = 0.0f;
	  pid->Last_DIF_x = 0.0f;
	  pid->Last_DIF_y = 0.0f;
	  pid->Integral_DIF_x = 0.0f;
		pid->Integral_DIF_y = 0.0f;
	
	  pid->Pwm =0;
    pid->Error =0;
    pid->Error_Last = 0;
    pid->V_x = 0.0f;
    pid->V_y = 0.0f;
    pid->V_z = 0.0f;
    pid->Vz = 0;
		pid->Error1 = 0;
		pid->Error_Last1 = 0;
		pid->Integral_Error1 = 0;
		pid->mode = CHASSIS_MODE_STOP;
}


void pidClear(PID_t *pid)
{
	  pid->now_y = y1*254647.91f;
    pid->now_x = x1*254647.91f;
	  pid->Last_DIF_x = 0.0f;
	  pid->Last_DIF_y = 0.0f;
	  pid->Integral_DIF_x = 0.0f;
		pid->Integral_DIF_y = 0.0f;
		
		pid->Pwm =0;
    pid->Error =0;
    pid->Error_Last = 0;
    pid->V_x = 0.0f;
    pid->V_y = 0.0f;
    pid->V_z = 0.0f;
    pid->Vz = 0;
		pid->Error1 = 0;
		pid->Error_Last1 = 0;
		pid->Integral_Error1 = 0;
		MotorSpeedA=0;
		MotorSpeedB=0;
		MotorSpeedC=0;
		MotorSpeedD=0;
		pid->mode = CHASSIS_MODE_STOP;
}
