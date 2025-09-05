#include "HWT101.h"
//#include "Debug.h"

#include "vofa.h" 

uint8_t  rx_buffer[20];       // ?????
float  current_yaw = 0; 
//int16_t  current_gyro_z = 0; 

volatile uint8_t packet_received = 0;  // ?????????


#pragma import(__use_no_semihosting)     //???????,????????C????????
/* ?? _sys_exit() ?????????? */
 
void _sys_exit(int x)
 
{
 
    x = x;
 
}
 
/* ?????????? */
 
struct __FILE
 
{
 
    int handle;
 
};
 
FILE __stdout;

int fputc(int ch, FILE *f)
{
  HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, 0xffff);
  return ch;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
//    static uint8_t RxState = 0;     // ?????
//    static uint8_t pRxPacket = 0;   // ?????

//    if (huart->Instance == USART6) {
//        uint8_t RxData = rx_buffer[pRxPacket];  // ????????

//        switch (RxState) {
//            case 0:  // ????0x55
//                if (RxData == 0x55) {
//                    rx_buffer[pRxPacket++] = RxData;
//                    RxState = 1;
//                }
//                break;
//            case 1:  // ????0x53
//                if (RxData == 0x53) {
//                    rx_buffer[pRxPacket++] = RxData;
//                    RxState = 2;
//                } else {
//                    RxState = 0;  // ????,?????
//                    pRxPacket = 0;
//                }
//                break;
//            case 2:  // ??????
//                if (pRxPacket < 11) {
//                    rx_buffer[pRxPacket++] = RxData;
//                } else {
//                    // ??Yaw??(???)
//                    int16_t yaw_raw = (rx_buffer[7] << 8) | rx_buffer[6];
//                    current_yaw = (float)yaw_raw * 180.0f / 32768.0f;
//                    packet_received = 1;  // ?????????
//                    pRxPacket = 0;
//                    RxState = 0;
//                }
//                break;
//        }

//        // ?????????
//        if (pRxPacket < sizeof(rx_buffer)) {
//            HAL_UART_Receive_IT(huart, &rx_buffer[pRxPacket], 1);
//        }
//    }

				if(huart->Instance==UART4)//?????2
				{
						Mv_Handle();
					HAL_UART_Receive_IT(huart, &Mv_rxbyte, 1);
				}
		else if(huart->Instance==USART2)//?????2
    {
        RxLine++;                      //????????,?????????1
        DataBuff[RxLine-1]=RxBuffer[0];  //????????????????
        if(RxBuffer[0]==0x21)            //???????,?????????,??????,????????,????0x21
        {
            USART_PID_Adjust(1);//???????????
            memset(DataBuff,0,sizeof(DataBuff));  //??????
            RxLine=0;  //??????
        }
        RxBuffer[0]=0;
        HAL_UART_Receive_IT(huart, (uint8_t *)RxBuffer, 1); //???????,???????????,???????????????
    }
}




struct HWT101_TypeDef HWT101 = {
    .RxBuffer = {0},
    .Yaw      = 0,
};

void HWT101_SetReceiveToIdle(void)
{
    HAL_UARTEx_ReceiveToIdle_DMA(&HWT101_UART, HWT101.RxBuffer, HWT101_RXBUFFER_SIZE);
}

void HWT101_DefaultCallback(void)
{
    HWT101.Yaw   = (short)((short)HWT101.RxBuffer[18] << 8 | HWT101.RxBuffer[17]) * 180.0 / 32768;
}

	//    static uint8_t RxState = 0;      // ?????
//    static uint8_t pRxPacket = 0;    // ?????
//    static uint8_t is_angle_data = 0; // ?????????(0=??,1=??,2=???)

//    if (huart->Instance == USART6) 
//			{
//        uint8_t RxData = rx_buffer[pRxPacket];  // ??????

//        switch (RxState) {
//            case 0:  // ????0x55
//                if (RxData == 0x55) {
//                    rx_buffer[pRxPacket++] = RxData;
//                    RxState = 1;
//                    is_angle_data = 0; // ?????????
//                }
//                break;
//            case 1:  // ???????
//                if (RxData == 0x53) {
//                    // ?????
//                    rx_buffer[pRxPacket++] = RxData;
//                    RxState = 2;
//                    is_angle_data = 1;
//                } else if (RxData == 0x52) {
//                    // ??????
//                    rx_buffer[pRxPacket++] = RxData;
//                    RxState = 2;
//                    is_angle_data = 2;
//                } else {
//                    // ?????,?????
//                    RxState = 0;
//                    pRxPacket = 0;
//                }
//                break;
//            case 2:  // ?????????
//                if (pRxPacket < 11) { // ???????????11??
//                    rx_buffer[pRxPacket++] = RxData;
//                } else {
//                    // ????????
//                    if (is_angle_data == 1) {
//                        // ????(Yaw)
//                        int16_t yaw_raw = (rx_buffer[7] << 8) | rx_buffer[6];
//                        current_yaw = yaw_raw * 180.0f / 32768.0f;
//                    } else if (is_angle_data == 2) {
//                        // ?????(Gyro Z)
//                        int16_t gyro_z_raw = (rx_buffer[7] << 8) | rx_buffer[6];
//                        current_gyro_z = gyro_z_raw * 2000.0f / 32768.0f; // ????±2000°/s
//                    }
//                    packet_received = 1;  // ?????????
//                    pRxPacket = 0;
//                    RxState = 0;
//                }
//                break;
//        }

//        // ?????????
//        if (pRxPacket < sizeof(rx_buffer)) {
//            HAL_UART_Receive_IT(huart, &rx_buffer[pRxPacket], 1);
//        }
//    }
