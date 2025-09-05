#include "motor.h"
#include "math.h"
#include "encoder.h"
#include "HWT101.h"
#include "vofa.h" 


#define PWM_MAX 5200
#define PWM_MIN -5200
#define yaw_PARAMETER     85
#define PI 3.14159265358979f
#define DEG2RAD(x) ((x) * PI / 180.0f)

PID_t pid[4];
float Kp=1.1, Ki=0.573;//速度环PI系数
float Position_Kp=0.015, Position_Ki=0, Position_Kd=0.004;
float yawKp=13.2, yawKi=0.12,yawKd=0.8;//PI系数


//float Kp=1.92, Ki=0.6;//速度环PI系数
//float Position_Kp=0.012, Position_Ki=0.0003, Position_Kd=0.0059;
//float yawKp=12.2, yawKi=0.11,yawKd=0.8;//PI系数

extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;
extern TIM_HandleTypeDef htim6;
extern TIM_HandleTypeDef htim8;

//int Vx=0;//全局变量，移动速度设置
//int Vy=0;
//int	Vz=0;

float SpeedTargetA=0;	//速度目标值！！！！
float SpeedTargetB=0;
float SpeedTargetC=0;
float SpeedTargetD=0;

float CurrentPwmA,CurrentPwmB,CurrentPwmC,CurrentPwmD;

int MotorOutputA=0;	//电机PWM输出
int MotorOutputB=0;
int MotorOutputC=0;
int MotorOutputD=0;

float now_x;float now_y;float targetyaw=0;
float x1 = 0, y1 = 0;


int stoptag=0;//底盘运动停止标志，当0时停止

int abs(int p)
{
	if(p>0)
		return p;
	else
		return -p;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* tim_baseHandle)
{	/******************************************************************************************/
	//利用定时器6的中断完成底盘4个电机速度pi控制的过程

	if(tim_baseHandle->Instance == htim6.Instance)//定时器6每10ms秒进一次中断
	{ 
		if(stoptag!=0)															//停止标志位
		{
			switch(stoptag)
			{
				case 1:Load(5000,5000,5000,5000); break;        //forword
				case 2:Load(-5000,5000,-5000,5000);break;       //right
				case 3:Load(5000,-5000,5000,-5000);break;       //left
				case 4:Load(-5000,-5000,-5000,-5000);break;     //back
				case 5:Load(0,0,0,0);break;     //back

			}
		}
	else{

			GetSpeed();															//读取当前编码器读数，即速度
//			static float x,y,x_est,y_est,e_est,e_mea=180,k,last_e_est=10,last_x_est=200;	
				float V_x=(MotorSpeedD-MotorSpeedC+MotorSpeedB-MotorSpeedA)/4;
				float V_y=(MotorSpeedB+MotorSpeedC+MotorSpeedA+MotorSpeedD)/4;
//			float yaw=current_yaw>1.2f?current_yaw:(current_yaw<-1.2f?current_yaw:0);
//				now_x+= V_x * cos(yaw) - V_y * sin(yaw); //编码器读数(速度)积分得到位置
//				now_y+=V_x * sin(yaw) + V_y * cos(yaw);

//				k=last_e_est/(last_e_est+e_mea);
//				x_est=k*x+(1-k)*last_x_est;
//				e_est=(1-k)*last_e_est;
//				last_x_est=x_est;
//				last_e_est=e_est;
//				now_x+=(MotorSpeedD-MotorSpeedC+MotorSpeedB-MotorSpeedA)/4;		
//				now_y+=(MotorSpeedB+MotorSpeedC+MotorSpeedA+MotorSpeedD)/4;
				pid->now_x+= V_x * cos(DEG2RAD(HWT101.Yaw)) - V_y * sin(DEG2RAD(HWT101.Yaw)); //编码器读数(速度)积分得到位置
				pid->now_y+= V_x * sin(DEG2RAD(HWT101.Yaw)) + V_y * cos(DEG2RAD(HWT101.Yaw));
				My_Cascade_PID(pid->now_x, pid->now_y, x1, y1, targetyaw);
				Load(MotorOutputA,MotorOutputB,MotorOutputC,MotorOutputD);//跟新pwm
//			Load(-10000,10000,-10000,10000);//跟新pwm
	}

	}
	/******************************************************************************************/
}


/******************************************************************************
函数功能：底盘移动速度控制
人口参数：x方向平移速度，y方向平移速度，z轴旋转速度
返回值：无
***************************************///保守各分速度范围-20~20，无单位
//当只有平移时x或y速度范围-60~60，无单位
void speed_move(int Vx,int Vy,int Vz)			//			+y
{										//			 |
	SpeedTargetA=-Vx+Vy-Vz*(yaw_PARAMETER);			//			 |
	SpeedTargetB= Vx+Vy-Vz*(yaw_PARAMETER);			//		+z<--|---	
	SpeedTargetC=-Vx+Vy+Vz*(yaw_PARAMETER);			//			 |
	SpeedTargetD= Vx+Vy+Vz*(yaw_PARAMETER);			//			 O----------+x0+		
										//
}


//串级PID的实现（外环位置环，内环速度环）
void My_Cascade_PID(float n_x,float n_y,float target_x, float target_y,float angle_z)
{
	//外环
	static float  DIF_x,DIF_y,Bias; //静态变量，函数调用结束后其值依然存在
	DIF_x = target_x*254647.91f - n_x;
	DIF_y = target_y*254647.91f - n_y;

	Bias = My_Sqrt(DIF_x,DIF_y);									//两个点之间的直线距离（误差）

//	Integral_Bias+=Bias;
	pid->Integral_DIF_x+=DIF_x;
	pid->Integral_DIF_y+=DIF_y;
//	if(Integral_DIF_x> 1000) Integral_DIF_x= 1000;	//积分限幅 防止到达目标位置后过冲
//	if(pid->Integral_DIF_y<-1000) pid->Integral_DIF_y=-1000;	//积分限幅 防止到达目标位置后过冲
	
	pid->V_x = Position_Kp * DIF_x + Position_Ki * pid->Integral_DIF_x + Position_Kd*(DIF_x - pid->Last_DIF_x);
	pid->V_y = Position_Kp * DIF_y + Position_Ki * pid->Integral_DIF_y + Position_Kd*(DIF_y - pid->Last_DIF_y);
	pid->Last_DIF_y=DIF_y; pid->Last_DIF_x=DIF_x;
	
	pid->V_z = Yawpid(HWT101.Yaw,targetyaw);   
	if(Bias<12000.0f) 
	{
		for (uint8_t i = 0; i < 4; i++)
		pidClear(&pid[i]);
		Load(0,0,0,0);
	}
	else
	{
		pid->mode = CHASSIS_MODE_POSITION;
	}
	//内环
	speed_move(pid->V_x, pid->V_y, pid->V_z);
  CurrentPwmA=MotorSpeedA*5.416;
  CurrentPwmB=MotorSpeedB*5.416;
  CurrentPwmC=MotorSpeedC*5.416;
  CurrentPwmD=MotorSpeedD*5.416;
	MotorOutputA = Speedpid(&pid[0],CurrentPwmA,SpeedTargetA);
	MotorOutputB = Speedpid(&pid[1],CurrentPwmB,SpeedTargetB);
	MotorOutputC = Speedpid(&pid[2],CurrentPwmC,SpeedTargetC);
	MotorOutputD = Speedpid(&pid[3],CurrentPwmD,SpeedTargetD);

//	MotorOutputA = Speedpid_A(CurrentPwmA,SpeedTargetA);
//	MotorOutputB = Speedpid_B(CurrentPwmB,SpeedTargetB);
//	MotorOutputC = Speedpid_C(CurrentPwmC,SpeedTargetC);
//	MotorOutputD = Speedpid_D(CurrentPwmD,SpeedTargetD);
}

/**************************************************************************
函数功能：增量偏航pi控制器
入口参数：偏航角，目标角度
返回  值：D盘z轴速度（-20到20）
**************************************************************************/

int Yawpid(int yaw,int Targetyaw)
{
  static int Vz,Error,Error_Last1,Integral_Error;
	Error=yaw-Targetyaw;				
	Integral_Error+=Error;
//	if(Error<2&&Error>-2)Error=0;//死区控制
	if(Integral_Error> 10) Integral_Error= 10;
	if(Integral_Error< -10) Integral_Error= -10;
	
	Vz=yawKp*Error + yawKi*Integral_Error + yawKd*(Error-Error_Last1);

	Error_Last1=Error;//保存上一次偏差
    
		if(Vz> 1000) Vz= 1000;	//限制上下限，防止超出速度量程
    if(Vz<-1000) Vz=-1000;
   
	return Vz;
}



/**************************************************************************
函数功能：增量速度pi控制器
入口参数：编码器测量值，目标速度
返回  值：电机PWM
**************************************************************************/
int Speedpid(PID_t *pid,int Speed,int Target)//速度内环控制
{
	pid->Error = Target-Speed;				//偏差 = 目标速度 - 实际速度
//	if(Error<180&&Error>-180) Error=0;
	pid->Pwm += Kp*(pid->Error-pid->Error_Last) + Ki * pid->Error;
	
	pid->Error_Last = pid->Error;//保存上一次偏差
    
	if(pid->Pwm > PWM_MAX) pid->Pwm = PWM_MAX;	//限制上下限，防止超出PWM量程
    if(pid->Pwm < PWM_MIN) pid->Pwm =PWM_MIN;

    return pid->Pwm;
}


//int Speedpid_A(int Speed,int Target)//速度内环控制
//{
//   static int Pwm,Error,Error_Last;	//偏差 = 目标速度 - 实际速度
//	Error=Target-Speed;				//偏差 = 目标速度 - 实际速度
////	if(Error<180&&Error>-180) Error=0;
//	Pwm+=Kp*(Error-Error_Last)+Ki * Error;
//	
//	Error_Last=Error;//保存上一次偏差
//    
//	if(Pwm> PWM_MAX) Pwm= PWM_MAX;	//限制上下限，防止超出PWM量程
//    if(Pwm<PWM_MIN) Pwm=PWM_MIN;

//    return Pwm;
//}




void Load(int moto1,int moto2,int moto3,int moto4)			//-7200~7200
{
	if(moto1<0)
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_SET);
	}
	__HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_1,abs(moto1));
	//2
	if(moto2>0)
	{
		HAL_GPIO_WritePin(GPIOF,GPIO_PIN_14,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOG,GPIO_PIN_1,GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOF,GPIO_PIN_14,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOG,GPIO_PIN_1,GPIO_PIN_SET);
	}
	__HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_2,abs(moto2));
	//3
	if(moto3>0)
	{
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_5,GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_5,GPIO_PIN_SET);
	}
	__HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_3,abs(moto3));
	//4
	if(moto4<0)
	{
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_3,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_3,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET);
	}
	__HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_4,abs(moto4));
}




void MOTOR_Init(void)
{
	HAL_TIM_PWM_Start(&htim8,TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim8,TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim8,TIM_CHANNEL_3);
  HAL_TIM_PWM_Start(&htim8,TIM_CHANNEL_4);
  HAL_TIM_Encoder_Start(&htim1,TIM_CHANNEL_ALL);
  HAL_TIM_Encoder_Start(&htim2,TIM_CHANNEL_ALL);
	HAL_TIM_Encoder_Start(&htim3,TIM_CHANNEL_ALL);
  HAL_TIM_Encoder_Start(&htim4,TIM_CHANNEL_ALL);

}

float  My_Sqrt(float num1,float  num2)
{
	float num = num1 * num1 + num2 * num2;
	return sqrt(num);
}
