#include "Open_Mv.h"
 uint8_t rec_data_buff[50];
int MV_x=0,MV_y=0;
void Mv_Handle(void)
{
	static char i=0;

		rec_data_buff[i]=Mv_rxbyte; 	
		i++;
		if(i == 2)
		{
			if((rec_data_buff[0] != 0x24) || ((rec_data_buff[1] != 0x23)))      
			{
				i=0;
			}
		}
		if(i == recBuff_length)     //一帧数据接收完毕
		{
			i=0;                        //从头开始接收
		}
		MV_x = rec_data_buff[2]*256+rec_data_buff[3];      //blob.cx() 的值
		MV_y = rec_data_buff[4]*256+rec_data_buff[5];    //blob.cy() 的值

}

