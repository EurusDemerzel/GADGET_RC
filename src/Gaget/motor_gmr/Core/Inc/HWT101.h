#ifndef __HWT101_H__
#define __HWT101_H__
#include "main.h"
#include "Open_Mv.h"
#include "usart.h"
extern UART_HandleTypeDef huart2;
extern float  current_yaw ;     // ????(?)


#define HWT101_UART huart6
#define HWT101_RXBUFFER_SIZE 64

struct HWT101_TypeDef {
    uint8_t RxBuffer[HWT101_RXBUFFER_SIZE];
    float Yaw;

};

extern struct HWT101_TypeDef HWT101;

void HWT101_SetReceiveToIdle(void);
void HWT101_DefaultCallback(void);
#endif // !__HWT101_H__
