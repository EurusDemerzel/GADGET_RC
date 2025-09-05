#include "vofa.h" 


/*
 * ???DataBuff????
 * ?????????
 */
float Get_Data(void)
{
    uint8_t data_Start_Num = 0; // ??????????
    uint8_t data_End_Num = 0; // ??????????
    uint8_t data_Num = 0; // ??????
    uint8_t minus_Flag = 0; // ???????
    float data_return = 0; // ???????
    for(uint8_t i=0;i<200;i++) // ???????????
    {
        if(DataBuff[i] == '=') data_Start_Num = i + 1; // +1???????????
        if(DataBuff[i] == '!')
        {
            data_End_Num = i - 1;
            break;
        }
    }
    if(DataBuff[data_Start_Num] == '-') // ?????
    {
        data_Start_Num += 1; // ????????
        minus_Flag = 1; // ??flag
    }
    data_Num = data_End_Num - data_Start_Num + 1;
		if(data_Num == 1) // ???4?
    {
        data_return = DataBuff[data_Start_Num]-48;
    }   
		if(data_Num == 4) // ???4?
    {
        data_return = (DataBuff[data_Start_Num]-48)  + (DataBuff[data_Start_Num+2]-48)*0.1f +
                (DataBuff[data_Start_Num+3]-48)*0.01f;
    }
    else if(data_Num == 5) // ???5?
    {
        data_return = (DataBuff[data_Start_Num]-48)*10 + (DataBuff[data_Start_Num+1]-48) + (DataBuff[data_Start_Num+3]-48)*0.1f +
                (DataBuff[data_Start_Num+4]-48)*0.01f;
    }
    else if(data_Num == 6) // ???6?
    {
        data_return = (DataBuff[data_Start_Num]-48)*100 + (DataBuff[data_Start_Num+1]-48)*10 + (DataBuff[data_Start_Num+2]-48) +
                (DataBuff[data_Start_Num+4]-48)*0.1f + (DataBuff[data_Start_Num+5]-48)*0.01f;
    }
		else if(data_Num == 7) // ???7?
    {
        data_return = (DataBuff[data_Start_Num]-48)*1000 + (DataBuff[data_Start_Num+1]-48)*100 + (DataBuff[data_Start_Num+2]-48)*10 + (DataBuff[data_Start_Num+3]-48)+
                (DataBuff[data_Start_Num+5]-48)*0.1f + (DataBuff[data_Start_Num+6]-48)*0.01f;
    }

    if(minus_Flag == 1)  data_return = -data_return;
//    printf("data=%.2f\r\n",data_return);
    return data_return;
}


/*
 * ????????PID??
 */
void USART_PID_Adjust(uint8_t Motor_n)
{
    float data_Get = Get_Data(); // ????????
//    printf("data=%.2f\r\n",data_Get);

        if(DataBuff[0]=='P' && DataBuff[1]=='1') // ???P
            Kp = data_Get;
        else if(DataBuff[0]=='I' && DataBuff[1]=='1') // ???I
            Ki = data_Get;
				else if(DataBuff[0]=='P' && DataBuff[1]=='3') // ???P
            yawKp = data_Get;
        else if(DataBuff[0]=='I' && DataBuff[1]=='3') // ???I
            yawKi= data_Get;
				else if(DataBuff[0]=='D' && DataBuff[1]=='3') // ???I
            yawKd= data_Get;
        else if(DataBuff[0]=='P' && DataBuff[1]=='2') // ???P
            Position_Kp = data_Get;
        else if(DataBuff[0]=='I' && DataBuff[1]=='2') // ???I
            Position_Ki = data_Get;
        else if(DataBuff[0]=='D' && DataBuff[1]=='2') // ???D
            Position_Kd = data_Get;
				else if(DataBuff[0]=='D' && DataBuff[1]=='i' ) //????
            stoptag = data_Get;
        else if(DataBuff[0]=='S' && DataBuff[1]=='p') //????
            SpeedTargetC= data_Get;
        else if((DataBuff[0]=='P' && DataBuff[1]=='o') && DataBuff[2]=='1') //????
            y1 = data_Get;
        else if((DataBuff[0]=='P' && DataBuff[1]=='o') && DataBuff[2]=='2') //????
            x1= data_Get;
   

}

