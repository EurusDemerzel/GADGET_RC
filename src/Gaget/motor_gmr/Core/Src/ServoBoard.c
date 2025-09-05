#include "ServoBoard.h"
#include "stdarg.h"
#include <string.h>
#include <stdio.h>
// ?????,??????#xPxxxTxx#xPxxxTxx\r\n ?????#xG#xG...Cx\r\n
// ???????????????,??????...

char ServoBoard_TX_Buffer[64];
char str_buff[16];

uint8_t Servo_getcmdlenth(char *str)
{
    uint8_t i = 0;
    while (str[i++] != '\n')
    {
    }
    return i;
}

void Servo_Stop(void)
{

	HAL_UART_Transmit(&ServoBoard_UART, (uint8_t *)"#STOP\r\n", 7, 500);
	Servo_Buffer_Clear();

}	


/// @brief ??????????
/// @param servo_x ?????,??????????
/// @param duty ???,500?2500
/// @param time ?????,100?9999
void Servo_SingleServoSingleAct(Servo_Single_enum servo_x, uint16_t duty, uint16_t time)
{
    Servo_Buffer_Clear();
    if (servo_x < Servo_Num)
    {
        sprintf(ServoBoard_TX_Buffer, "#%dP%dT%d\r\n", servo_x, duty, time);
        HAL_UART_Transmit(&ServoBoard_UART, (uint8_t *)ServoBoard_TX_Buffer, CMDLENTH, 500);
    }
    Servo_Buffer_Clear();
    HAL_Delay(time);
}

/// @brief ?????
/// @param Servo_Group_x ?????
/// @param count ???????
void Servo_SingleGroupeAct(Servo_Group_enum Servo_Group_x, uint8_t count)
{
    Servo_Buffer_Clear();
    if (Servo_Group_x < Servo_Group_Num)
    {
        sprintf(ServoBoard_TX_Buffer, "#%dGC%d\r\n", Servo_Group_x, count);
        HAL_UART_Transmit(&ServoBoard_UART, (uint8_t *)ServoBoard_TX_Buffer, CMDLENTH, 500);
    }
    Servo_Buffer_Clear();
}

/// @brief ??????
/// @param time ?????????????
/// @param servo_num ?????
/// @param xxx ????,servo_x,duty,...????
void Servo_MultipleServoSingleAct(uint16_t time, int servo_num, ...)
{
    Servo_Buffer_Clear();
    va_list valist;
    uint8_t i;
    uint8_t p;
    uint16_t duty;
    va_start(valist, servo_num);
    for (i = 0; i < servo_num; ++i)
    {
        p = va_arg(valist, int);
        duty = va_arg(valist, int);
        sprintf(str_buff, "#%dP%d", p, duty);
        strcat(ServoBoard_TX_Buffer, str_buff);
    }
    sprintf(str_buff, "T%d\r\n", time);
    strcat(ServoBoard_TX_Buffer, str_buff);
    va_end(valist);

    HAL_UART_Transmit(&ServoBoard_UART, (uint8_t *)ServoBoard_TX_Buffer, CMDLENTH, 500);
    HAL_Delay(time);
    Servo_Buffer_Clear();
}

/// @brief ?????
/// @param count ????
/// @param group_num ?????
/// @param  x ?????
void Servo_MultipleGroupAct(uint8_t count, int group_num, ...)
{
    Servo_Buffer_Clear();
    va_list valist;
    uint8_t i;
    uint8_t g;
    va_start(valist, group_num);
    for (i = 0; i < group_num; ++i)
    {
        g = va_arg(valist, int);
        sprintf(str_buff, "#%dG", g);
        strcat(ServoBoard_TX_Buffer, str_buff);
    }
    sprintf(str_buff, "C%d\r\n", count);
    strcat(ServoBoard_TX_Buffer, str_buff);
    va_end(valist);

    HAL_UART_Transmit(&ServoBoard_UART, (uint8_t *)ServoBoard_TX_Buffer, CMDLENTH, 500);
    Servo_Buffer_Clear();
}

// ???????
void Servo_Buffer_Clear(void)
{
    memset(ServoBoard_TX_Buffer, 0, 64);
    memset(str_buff, 0, 16);
}
