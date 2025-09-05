#ifndef __TCRT5000_H_
#define __TCRT5000_H_

#include "main.h"
#include "gpio.h"

#define MAX_GAP_TIME 500

typedef enum
{
    Front_1,
    Front_2,
    Front_3,
    Front_4,
    Front_5,
    Front_Num,
}__Front_Port;

typedef enum
{
    Left_1,
    Left_2,
    Left_3,
    Left_4,
    Left_5,
    Left_Num,
}__Left_Port;

typedef enum
{
    Right_1,
    Right_2,
    Right_3,
    Right_4,
    Right_5,
    Right_Num,
}__Right_Port;

typedef struct
{
    uint8_t Flag;//
    int16_t dir;
    uint16_t degree;
}tcrt5000_Sign;

static GPIO_TypeDef *Front_Port_List[Front_Num] = {Front_1_GPIO_Port, Front_2_GPIO_Port, Front_3_GPIO_Port, Front_4_GPIO_Port, Front_5_GPIO_Port};
static uint16_t Front_Pin_List[Front_Num] = {Front_1_Pin, Front_2_Pin, Front_3_Pin, Front_4_Pin, Front_5_Pin};

static GPIO_TypeDef *Left_Port_List[Front_Num] = {Left_1_GPIO_Port, Left_2_GPIO_Port, Left_3_GPIO_Port, Left_4_GPIO_Port, Left_5_GPIO_Port};
static uint16_t Left_Pin_List[Front_Num] = {Left_1_Pin, Left_2_Pin, Left_3_Pin, Left_4_Pin, Left_5_Pin};

static GPIO_TypeDef *Right_Port_List[Front_Num] = {Right_1_GPIO_Port, Right_2_GPIO_Port, Right_3_GPIO_Port, Right_4_GPIO_Port, Right_5_GPIO_Port};
static uint16_t Right_Pin_List[Front_Num] = {Right_1_Pin, Right_2_Pin, Right_3_Pin, Right_4_Pin, Right_5_Pin};


void is_InSign(tcrt5000_Sign *tcrt);
void Front(void);
void Front_Check(tcrt5000_Sign *tcrt);
void Left_Check(tcrt5000_Sign *tcrt);
void Right_Check(tcrt5000_Sign *tcrt);
void Left_Check_New(tcrt5000_Sign *tcrt);
void Front_Check_New(tcrt5000_Sign *tcrt);
void Right_Check_New(tcrt5000_Sign *tcrt);

void Left_Check_Read(tcrt5000_Sign *tcrt);
void Right_Check_Read(tcrt5000_Sign *tcrt);
void ttcrt_clear(tcrt5000_Sign *tcrt);


extern tcrt5000_Sign Front_Sign;
extern tcrt5000_Sign Left_Sign;
extern tcrt5000_Sign Right_Sign;
#endif
