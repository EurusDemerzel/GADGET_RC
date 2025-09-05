#include "ServoControl.h"
#include "stdio.h"
//#include "ATS522.h"
//#include "tim.h"

#define One_Ball = 166;       // ?????????166,????????
uint8_t Dir_index      = 0;   // ????????
uint8_t CaughtBall[12] = {0}; // ?????
uint8_t Ball[5][5]     = {0}; // ????

void ServoControl_init(void)
{
    // #1P1500#2P1054#3P2183#4P2181#5P1356#6P1294#7P1294#8P1600T1000
    Servo_MultipleServoSingleAct(
        2500, 8,
        cangku, 1500,
        yuntai, 1500,
        arm1, 1500,
        arm2, 1500,
        arm3, 1500,
        paw1, 1500,
        paw2, 1500,
        arm4, 1500);
}

/// @brief ?????,?????12??
/// @param index
void ServoControl_setDir(uint8_t index, uint16_t time)
{
    // Servo_SingleServoSingleAct(yuntai, 600 + 166.66 * index, time);
    switch (index) {
        case 0:
            Servo_SingleServoSingleAct(cangku, 583, time);
            break;
        case 1:
            Servo_SingleServoSingleAct(cangku, 750, time);
            break;
        case 2:
            Servo_SingleServoSingleAct(cangku, 917, time);
            break;
        case 3:
            Servo_SingleServoSingleAct(cangku, 1083, time);
            break;
        case 4:
            Servo_SingleServoSingleAct(cangku, 1250, time);
            break;
        case 5:
            Servo_SingleServoSingleAct(cangku, 1417, time);
            break;
        case 6:
            Servo_SingleServoSingleAct(cangku, 1583, time);
            break;
        case 7:
            Servo_SingleServoSingleAct(cangku, 1750, time);
            break;
        case 8:
            Servo_SingleServoSingleAct(cangku, 1917, time);
            break;
        case 9:
            Servo_SingleServoSingleAct(cangku, 2083, time);
            break;
        case 10:
            Servo_SingleServoSingleAct(cangku, 2250, time);
            break;
        case 11:
            Servo_SingleServoSingleAct(cangku, 2417, time);
            break;
    }
}

/// @brief ??????????
/// @param index
//void ServoControl_clockwise(uint8_t index)
//{
//    for (uint8_t i = 0; i < index; ++i) {
//        Servo_SingleServoSingleAct(cangku, 1800, 10);
//        HAL_Delay(300);
//        while (HAL_GPIO_ReadPin(Left_1_GPIO_Port, Left_1_Pin) == GPIO_PIN_RESET)
//				{
////					HAL_Delay(3);
//				}	
//        HAL_Delay(3);
//				while (HAL_GPIO_ReadPin(Left_1_GPIO_Port, Left_1_Pin) == GPIO_PIN_RESET){}
//        while (HAL_GPIO_ReadPin(Left_1_GPIO_Port, Left_1_Pin) == GPIO_PIN_SET)
//				{

//				}
//        HAL_Delay(2);				
//				while (HAL_GPIO_ReadPin(Left_1_GPIO_Port, Left_1_Pin) == GPIO_PIN_SET){}
//        Servo_SingleServoSingleAct(cangku, 1500, 10);
//    }
//}

void ServoControl_clockwise(uint8_t index)
{
    for (uint8_t i = 0; i < index; ++i) {
        Servo_SingleServoSingleAct(cangku, 1800, 10);
        //__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_3, 1500);
        HAL_Delay(1);
        while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_9) == GPIO_PIN_SET);
        HAL_Delay(20);
        while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_9) == GPIO_PIN_RESET);
        //__HAL_TIM_SetCompare(&htim4, TIM_CHANNEL_3, 1500);
//       Servo_Stop();
			Servo_SingleServoSingleAct(cangku, 1500, 10);
    }
}

//void ServoControl_clockwise(uint8_t index)
//{
//    for (uint8_t i = 0; i < index; ++i) {
//        Servo_SingleServoSingleAct(cangku, 1600, 10);
////			  while(1)
////				{
//////					Servo_SingleServoSingleAct(cangku, 1500, 10);
//////					HAL_Delay(3);
////					Servo_SingleServoSingleAct(cangku, 1700, 10);
////					HAL_Delay(190);
////					Servo_SingleServoSingleAct(cangku, 1500, 10);
////					HAL_Delay(300);
////				}
//        HAL_Delay(4);
//        while (HAL_GPIO_ReadPin(Left_1_GPIO_Port, Left_1_Pin) == GPIO_PIN_SET)
//				{
//				}
//        HAL_Delay(3);
//        while (HAL_GPIO_ReadPin(Left_1_GPIO_Port, Left_1_Pin) == GPIO_PIN_RESET)
//				{
//				}
//        Servo_SingleServoSingleAct(cangku, 1500, 10);
//    }
//}

/// @brief ??????????
/// @param index
void ServoControl_anticlockwise(uint8_t index)
{
    for (uint8_t i = 0; i < index; ++i) {

        HAL_Delay(600);
        Servo_SingleServoSingleAct(cangku, 1500, 100);
        HAL_Delay(100);
    }
}

/// @brief ????????
/// @param teamx
void ServoControl_ReadyCatchBall_indisk(team teamx)
{
    if (teamx == blue_team) {
        // #2P824T500 // ??,?????
			    Servo_MultipleServoSingleAct(
        2000, 2,
        yuntai, 822,
        arm1, 1579,
			  paw1, 1350,
        paw2, 1470);

    } else {
    }
    // #3P1976#4P1768#5P1356#6P961#7P1619T500
    Servo_MultipleServoSingleAct(
        1000, 3,
        arm2, 1748,
        arm3, 1295,
        arm4, 1743);
}
void ServoControl_ReadyCatchBall_lizhuang(team teamx)
{
    Servo_SingleServoSingleAct(cangku, 1570, 500);
    if (teamx == blue_team) {
        // #2P824T500 // ??,?????
        Servo_SingleServoSingleAct(yuntai, 635, 500);
    } else {
    }
    // #3P1976#4P1768#5P1356#8P1600T500
    Servo_MultipleServoSingleAct(
        2000, 4,
        arm1, 1500,
        arm2, 1082,
        arm3, 1726,
        arm4, 1533);

		    Servo_MultipleServoSingleAct(
        2000, 4,
        arm1, 1500,
        arm2, 1082,
        arm3, 1726,
        arm4, 1799);
    // #1P1500#2P824#3P1658#4P1379#5P755#6P971#7P1529#8P1600T500
    Servo_MultipleServoSingleAct(
        2000, 2,
        paw1, 1683,
        paw2, 1738);
}

/// @brief ?????
/// @param teamx
/// @param height ?????????
void ServoControl_ReadyCatchBall_inplatform(team teamx, uint8_t heightx)
{
    if (teamx == red_team) {
        // #2P1820#8P588T1000
        Servo_MultipleServoSingleAct(
            1000, 2,
            yuntai, 1820,
            arm4, 588);
    } else {
    }
    // ??????,??????
    switch (heightx) {
        // #3P2076#4P1879#5P1093#6P941#7P1676T1000
        case 0:
						Servo_MultipleServoSingleAct(
            1000, 5,
            arm1, 2076,
            arm2, 1879,
            arm3, 1093,
            paw1, 941,
            paw2, 1676);
        case 1:
            // #2P1820#3P2129#4P2071#5P1356#6P1109#7P1463#8P588T1000
            Servo_MultipleServoSingleAct(
                1000, 7,
                yuntai, 1820,
                arm1, 2129,
                arm2, 2071,
                arm3, 1356,
                paw1, 1109,
                paw2, 1463,
                arm4, 588);
            break;
        case 2: // ??
            // #3P1718#4P1478#5P797#6P1100#7P1400#8P647T1000
            Servo_MultipleServoSingleAct(
                1000, 6,
                arm1, 1718,
                arm2, 1478,
                arm3, 797,
                paw1, 1100,
                paw2, 1400,
                arm4, 647);
            break;
        case 3:
            // #3P1743#4P1587#5P869#6P1141#7P1520#8P647T500
            Servo_MultipleServoSingleAct(
                500, 6,
                arm1, 1743,
                arm2, 1587,
                arm3, 869,
                paw1, 1141,
                paw2, 1520,
                arm4, 647);
            break;
    }
}

/// @brief ??
/// @param teamx
void ServoControl_CatchBall(void)
{
    // #6P1426#7P1264T50
    Servo_MultipleServoSingleAct(
        25, 2,
        paw1, 1705,
        paw2, 1715);
}

/// @brief ????????
/// @param heightx
void ServoControl_SetHeight(uint8_t heightx, uint8_t teamx)
{
    if (teamx == red_team) {
        // #2P824T500 // ??,?????
        Servo_SingleServoSingleAct(yuntai, 822, 1000);
    } else {
    }
    switch (heightx) {
        case 1:
            // #3P2000#4P2500#5P2353#8P2500T500
            Servo_MultipleServoSingleAct(
                500, 4,
                arm1, 2000,
                arm2, 2500,
                arm3, 2353,
                arm4, 618);
            // #3P1654#4P2227#5P2500#8P2500T500
            Servo_MultipleServoSingleAct(
                500, 4,
                arm1, 1654,
                arm2, 2227,
                arm3, 2500,
                arm4, 2500);
            // #6P971#7P1588T200
            Servo_MultipleServoSingleAct(
                200, 2,
                paw1, 971,
                paw2, 1588);
            // #3P2000#4P2500#5P2353#8P2500T500
            Servo_MultipleServoSingleAct(
                500, 4,
                arm1, 2000,
                arm2, 2500,
                arm3, 2353,
                arm4, 2500);
            break;
        case 2:
            // #1P1500#2P824#3P2272#4P2382#5P1765#6P1294#7P1294#8P647T500
            Servo_MultipleServoSingleAct(
                500, 8,
                cangku, 1500,
                yuntai, 824,
                arm1, 2272,
                arm2, 2382,
                arm3, 1765,
                paw1, 1294,
                paw2, 1294,
                arm4, 647);
            // #3P2101#4P2500#5P2353#8P647T500
            Servo_MultipleServoSingleAct(
                500, 4,
                arm1, 2101,
                arm2, 2500,
                arm3, 2353,
                arm4, 647);
            // #1P1500#2P824#3P1664#4P2087#5P2435#6P1294#7P1294#8P618T500
            Servo_MultipleServoSingleAct(
                500, 8,
                cangku, 1500,
                yuntai, 824,
                arm1, 1664,
                arm2, 2087,
                arm3, 2435,
                paw1, 1294,
                paw2, 1294,
                arm4, 618);
            // #6P971#7P1588T200
            Servo_MultipleServoSingleAct(
                200, 2,
                paw1, 971,
                paw2, 1588);
            // #3P2272#4P2382#5P1765T700
            Servo_MultipleServoSingleAct(
                700, 3,
                arm1, 2272,
                arm2, 2382,
                arm3, 1765);

            break;
        case 3:
            // #3P2128#4P2009#5P1503#6P1368#7P1316#8P588T1000
            Servo_MultipleServoSingleAct(
                1000, 6, arm1, 2128, arm2, 2009, arm3, 1503, paw1, 1368, paw2, 1316, arm4, 588);
            // #3P1935#4P2215#5P2412T1000
            Servo_MultipleServoSingleAct(
                1000, 3, arm1, 1935, arm2, 2215, arm3, 2412);
            // #3P1726#4P2002#5P2412T500
            Servo_MultipleServoSingleAct(
                500, 3, arm1, 1726, arm2, 2002, arm3, 2412);
            // #6P971#7P1588T200 ????
            Servo_MultipleServoSingleAct(
                200, 2, paw1, 971, paw2, 1588);
            // #3P1935#4P2215#5P2412T500
            Servo_MultipleServoSingleAct(
                500, 3, arm1, 1935, arm2, 2215, arm3, 2412);
            // #3P2128#4P2009#5P1503#8P588T1000
            Servo_MultipleServoSingleAct(
                1000, 4, arm1, 2128, arm2, 2009, arm3, 1503, arm4, 588);
            break;

        default:
            break;
    }
}

void ServoControl_ReadBall(uint16_t time)
{
    // #2P605#8P1600T500 //????????
    Servo_MultipleServoSingleAct(
        time, 2,
        yuntai, 605,
        arm4, 1600);
    // #3P1887#4P2143#5P1279#8P1600T500 //???
    Servo_MultipleServoSingleAct(
        500, 4,
        arm1, 1887,
        arm2, 2143,
        arm3, 1279,
        arm4, 1600);
}
// ????????
void ServoControl_SaveBall(void)
{
	  Servo_MultipleServoSingleAct(
        20, 2,
        paw1, 1705,
        paw2, 1715);
//		Servo_SingleServoSingleAct(arm2, 300, 300);

    Servo_MultipleServoSingleAct(
        500, 3,
        arm2, 1500,
				arm3, 1500,
				arm4, 1387);
    
		Servo_MultipleServoSingleAct(
        1000, 3,
        arm2, 1521,
				arm3, 1829,
				arm4, 1392);
	
	  Servo_MultipleServoSingleAct(
        500, 2,
        paw1, 1500,
        paw2, 1500);		


}

/// @brief ?????index??????
/// @param index
void ServoControl_GetBall(void)
{

    // #3P2183#4P2181#5P1099#6P1141#7P1569#8P1600T500
    Servo_MultipleServoSingleAct(
        500, 6,
        arm1, 2183,
        arm2, 2181,
        arm3, 1099,
        paw1, 1141,
        paw2, 1569,
        arm4, 1600);
    // #3P2077#4P2219#5P1135#6P1146#7P1569#8P1600T500
    Servo_MultipleServoSingleAct(
        500, 6,
        arm1, 2077,
        arm2, 2219,
        arm3, 1135,
        paw1, 1146,
        paw2, 1569,
        arm4, 1600);
    ServoControl_CatchBall();
    // 4P2059T500
    Servo_MultipleServoSingleAct(
        500, 1,
        arm2, 2059);
    ServoControl_init();
    // #2P824T500 // ??,?????
    Servo_SingleServoSingleAct(yuntai, 824, 500);
}

void ServoControl_PutBall(uint8_t k,uint8_t i)
{
	ServoControl_setDir(k, k*500);
	ServoControl_GetBall();
	ServoControl_SetHeight(i, red_team);

}

/* ???????
#1P1500#2P1054#3P2183#4P2181#5P1356#6P1294#7P1294#8P1600T1000
#3P2183#4P2181#5P1099#6P1141#7P1569#8P1600T200
#3P2118#4P2219#5P1135#6P1146#7P1569#8P1600T200
#6P1368#7P1316T50
#3P1928#4P1790T50
#2P824T500
#3P2128#4P2009#5P1503#6P1368#7P1316#8P588T1000
#3P1935#4P2215#5P2412T1000
#3P2128#4P2009#5P1503#6P1368#7P1316#8P588T1000
 */
