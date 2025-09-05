#include "ATS522.h"
#define ATS522_STATUS_INDEX      4
#define ATS522_DATA_LENGTH_INDEX 3

struct ATS522_TypeDef ATS522 = {
    .RxBuffer   = {0},
    .TxBuffer   = {0},
    .RxDataSize = 0,
    .RxFlag     = 0,
    .Status     = 1,
    .Result     = 0,
    .InitFlag   = 0,
    .ResultFlag = 0,
    .DataLength = 0,
};


matrix_t matrix = {
	.matrix = {0},
	.row = {0},
	.column = {0},
	.hole_pos = 0
};


void ATS522_Decode(void)
{
    ATS522.DataLength = ATS522.RxBuffer[ATS522_DATA_LENGTH_INDEX];
    ATS522.Status     = ATS522.RxBuffer[ATS522_STATUS_INDEX];
    if (ATS522.DataLength) {
        ATS522.Result = ATS522.RxBuffer[ATS522_DATA_LENGTH_INDEX + 5];
    }
}

void ATS522_SetReceiveToIdle(void)
{
    HAL_UARTEx_ReceiveToIdle_DMA(&ATS522_UART, ATS522.RxBuffer, ATS522_RX_BUFFER_SIZE);
}

void ATS522_Init(void)
{
    ATS522_SetReceiveToIdle();
    for (uint8_t i = 0; i < 5; ++i) {
//        Debug_printf(&DEBUG_UART, Debug.TxBuffer, "ATS522 init Try:%d\n", i);
        HAL_Delay(500);
        HAL_UART_Transmit_DMA(&ATS522_UART, (uint8_t *)"\x06\x01\x41\x00\xB9\x03", 6);
        HAL_Delay(500);

        if (ATS522.RxFlag) {
            ATS522.RxFlag = 0;
            ATS522_Decode();
            if (ATS522.Status == 0) {
                ATS522.Status   = 1;
                ATS522.InitFlag = 1;
                break;
            }
        }
        HAL_Delay(800);
    }

}

/// @brief ????0,?1???
void ATS522_Read(void)
{
    for (uint8_t i = 0; i < 3; ++i) {
        HAL_UART_Transmit_DMA(&ATS522_UART, (uint8_t *)"\x20\x00\x22\x08\x00\xFF\xFF\xFF\xFF\xFF\xFF\x01\xD4\x03", 14);
        if (ATS522.RxFlag) {
            ATS522.RxFlag = 0;
            HAL_UART_Transmit_DMA(&ATS522_UART, (uint8_t *)"\x20\x00\x22\x08\x00\xFF\xFF\xFF\xFF\xFF\xFF\x01\xD4\x03", 14);
            HAL_Delay(100);
            ATS522.Status     = 1;
            ATS522.ResultFlag = 0;
            ATS522_Decode();
            if (ATS522.Status == 0) {
//                ATS522.Status     = 1;
                ATS522.ResultFlag = 1;
                break;
            }
        }
        HAL_Delay(100);
    }
		matrix.hole_pos++;
		matrix.row[matrix.hole_pos-1]=ATS522.Result/16;
		matrix.column[matrix.hole_pos-1]=ATS522.Result%16;
		ATS522.Result=0;
		for(uint8_t i=1;i<=6;i++)
		{
				matrix.matrix[matrix.row[matrix.hole_pos-1]-1][matrix.column[matrix.hole_pos-1]-1][i-1]=1;
		}
		matrix.matrix[matrix.row[matrix.hole_pos-1]-1][matrix.column[matrix.hole_pos-1]-1][matrix.hole_pos-1]=2;
}

void matrix_clear(void)
{
	memset(&matrix,0,sizeof(matrix_t));
}

