#include "process.h"
#include "tcrt5000.h"
#include "ServoControl.h"
#include "Open_Mv.h"
#include "ATS522.h"

void move(float x,float y)
{
	float bias=My_Sqrt((x1-x),(y1-y));
	x1=x; y1=y;
	HAL_Delay(bias*1000);
	while(pid->mode)
	{
		HAL_Delay(7);
	}
	HAL_Delay(1000);	
}	
void move_y(float y)
{
	float bias=My_Sqrt(0,(y1-y));
	y1=y;
	HAL_Delay(1000*bias);
	while(pid->mode)
	{
		HAL_Delay(7);
	}
	HAL_Delay(1000);	
}

void Approach_line(float x,tcrt5000_Sign *tcrt)
{
	x1=x;
	while(tcrt->degree!=5&&tcrt->degree!=4)
	{
		Right_Check_Read(tcrt);
		HAL_Delay(10);
	}
	ttcrt_clear(tcrt);
	x1=pid->now_x/254647.91f;
}

void Mv_Turntable(void)
{
	char i=MV_x;
	HAL_Delay(10);
	while(i==MV_x)
	{
		HAL_Delay(10);
	}	
	while(MV_x>10)
	{
		HAL_Delay(10);
	}
	
}

/*需要执行的所有任务*/

void blue_Turntable(void)
{
	ServoControl_init();
//	move(0.56,0);
//	move(0.56,3.955);
//	Approach_line(0.85,&Right_Sign);
	HAL_Delay(1000);	
	Turntable_Actions();
	//避障
	HAL_Delay(5000);	
	move(-0.6,3.42);
	move(0.56,2.4625+0.07);
	Approach_line(1.08,&Right_Sign);
	
	HAL_Delay(1000);	
//	move_y(2.4625+0.07);
//	HAL_Delay(1000);	
//	move_y(2.2675+0.07);
//	HAL_Delay(1000);	
//	move_y(2.0725+0.07);
//	HAL_Delay(1000);	
//	move_y(1.8775+0.07);
//	HAL_Delay(1000);	
	

// 	move(0,3.95);
	move(0.018,0.13);
}	

void Turntable_Actions(void)
{
	for(uint8_t i=0;i<12;i++)
	{
		ServoControl_init();
		ServoControl_clockwise(1);
		ServoControl_ReadyCatchBall_indisk(blue_team);
		Mv_Turntable();
		ServoControl_SaveBall(); 
	}

}	
void Warehouse_Actions(void)
{	

	for(uint8_t j=1;j<=4;j++)    //列
	{
		for(uint8_t k=1;k<=3;k++)
		{
				if(matrix.matrix[k-1][j-1][0]==1)
				{
						move_y(2.4625+0.07+0.195*(j-1));
					  break;
				}
		}
		
		for(uint8_t i=1;i<=3;i++)          //行
		{
				for(uint8_t k=1;k<=6;i++)
				{
						if(matrix.matrix[i-1][j-1][k]==2)
						{
								 ServoControl_PutBall(k,i);//从k孔拿出，放到i行仓库
						}

				}
		}
	}
	
	matrix_clear();
}
