#ifndef __BSP_CAN_H__
#define __BSP_CAN_H__

#include "main.h"
#include "can.h"
#include "rm_motor.h"
#include "dial.h"
#include "M3508.h"
#include "pid.h"

extern DJI_Motor_ControlTypeDef M2006_Motor;
extern DJI_Motor_ControlTypeDef M3508_Motor;
extern DJI_Motor_ControlTypeDef M6020_Motor;

void bsp_can_init();
#endif
