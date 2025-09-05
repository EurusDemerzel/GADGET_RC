#ifndef __SERVOBOARD_H__
#define __SERVOBOARD_H__

#include "usart.h"

#define SERVOSTOP HAL_UART_Transmit(&ServoBoard_UART, (uint8_t *)"#STOP\r\n", strlen("#STOP\r\n"), 500)

#define ServoBoard_UART huart3
#define CMDLENTH Servo_getcmdlenth(ServoBoard_TX_Buffer)

typedef enum
{
		paw1= 1,
    paw2,   
    arm1,
    arm2,
    arm3,
    arm4,
		yuntai,
		cangku,
    Servo_Num,
} Servo_Single_enum; // ??????

typedef enum
{
    Action_init = 1, // ??????
    Ready_to_catch,  // ????
    Catch_the_ball,  // ??
    loosenball,      // ??
    height1,         // ??????1
    height2,         // ??????2
    height3,         // ??????3
    readball,        // ???
    clockwise,       // ???
    anticlockwise,   // ???
    Servo_Group_10,
    Servo_Group_11,
    Servo_Group_Num,
} Servo_Group_enum; // ???????
void Servo_Stop(void);
void Servo_SingleServoSingleAct(Servo_Single_enum servo_x, uint16_t duty, uint16_t time);
void Servo_SingleGroupeAct(Servo_Group_enum Servo_Group_x, uint8_t count);
void Servo_MultipleServoSingleAct(uint16_t time, int servo_num, ...);
void Servo_Buffer_Clear(void);
void Servo_MultipleGroupAct(uint8_t count, int group_num, ...);

#endif
