#ifndef __ATS522_H__
#define __ATS522_H__
#include "main.h"
#include "usart.h"
#include <string.h>

#define ATS522_UART           huart5
#define ATS522_RX_BUFFER_SIZE 64
#define ATS522_TX_BUFFER_SIZE 64

struct ATS522_TypeDef {
    uint8_t RxBuffer[ATS522_RX_BUFFER_SIZE];
    uint8_t TxBuffer[ATS522_TX_BUFFER_SIZE];
    uint8_t RxDataSize;
    uint8_t RxFlag;
    uint8_t Status;
    uint8_t DataLength;
    uint8_t Result;     // ????16???
    uint8_t InitFlag;   // ?????
    uint8_t ResultFlag; // ????16???????
};

typedef struct Matrix_TypeDef{
		uint8_t matrix[3][4][6];
		uint8_t row[6];
		uint8_t column[6];
		uint8_t hole_pos;
} matrix_t;

extern struct ATS522_TypeDef ATS522;
extern matrix_t matrix;

void ATS522_SetReceiveToIdle(void);
void ATS522_Init(void);
void ATS522_Decode(void);
void ATS522_Read(void);
void matrix_clear(void);
#endif // !__ATS522_H__
