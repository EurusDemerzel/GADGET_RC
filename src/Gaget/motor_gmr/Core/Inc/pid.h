#ifndef __PID_H
#define __PID_H
#include "stm32f4xx_hal.h"
#include "encoder.h"
//#include "motor.h"
extern float x1,y1;
typedef struct _PID
{
		int Pwm,Error,Error_Last;
		float now_y,now_x,x1,y1;
		float V_x,V_y,V_z;
		int Vz,Error1,Error_Last1,Integral_Error1;
	  float  Last_DIF_x,Last_DIF_y,Integral_DIF_x,Integral_DIF_y;
		volatile uint8_t mode;
} PID_t;

void pidInit(PID_t *pid);
void pidClear(PID_t *pid);

typedef enum
{
    CHASSIS_MODE_STOP = 0,
    CHASSIS_MODE_POSITION,
    CHASSIS_MODE_SPIN,
    CHASSIS_MODE_ROTATE,
    CHASSIS_MODE_PATH,
    CHASSIS_MODE_SET,
} CHASSIS_MODE;

#endif
