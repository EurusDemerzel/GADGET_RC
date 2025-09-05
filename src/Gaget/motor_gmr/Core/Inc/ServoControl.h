#ifndef __SERVOCONTROL_H
#define __SERVOCONTROL_H
#include "main.h"
#include "ServoBoard.h"

// 9????????,1????0x14,3?????????,????

typedef enum {
    red_team,
    blue_team,
} team;

// ?????
void ServoControl_setDir(uint8_t index, uint16_t time);
void ServoControl_clockwise(uint8_t index);
void ServoControl_anticlockwise(uint8_t index);
void ServoControl_init(void);
void ServoControl_CatchBall(void);
void ServoControl_ReadyCatchBall_indisk(team teamx);
void ServoControl_ReadBall(uint16_t time);
void ServoControl_SaveBall(void);
void ServoControl_SetHeight(uint8_t heightx, uint8_t teamx);
void ServoControl_Ready_GetBall(uint8_t index);
void ServoControl_GetBall(void);
void ServoControl_ReadyCatchBall_inplatform(team teamx, uint8_t heightx);
void ServoControl_ReadyCatchBall_lizhuang(team teamx);
void ServoControl_PutBall(uint8_t k,uint8_t i);

extern uint8_t Dir_index;
extern uint8_t CaughtBall[12];
extern uint8_t Ball[5][5];

#endif // !__SERVOCONTROL_H
