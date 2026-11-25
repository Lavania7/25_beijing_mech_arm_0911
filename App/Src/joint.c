#include "joint.h"
#include "DM4340.h"
#include "math.h"
#include "dbus.h"
#include "main.h"
#include "gravity_cal.h"
#include <stdlib.h>

#define PI 3.1415926535

#define BACKARM_LIM -2.35f
#define FOREARM_LIM -2.35f
#define backarm_lim -0.60f
#define forearm_lim -0.60f

char init_flag=0; //0开始初始化（抬臂）、1初始化中（抬完臂了）、2回臂中、3回臂结束

joint_dataTypeDef joint_data={0};

void joint_init()
{
    DM_MotorGroup_Init(&hcan1, DM4340, 3, mit_mode);
    save_pos_zero(&hcan1, 0x05, mit_mode);
    HAL_Delay(20);
    save_pos_zero(&hcan1, 0x04, mit_mode);
    HAL_Delay(100);
    save_pos_zero(&hcan1, 0x03, mit_mode);
    HAL_Delay(300);
    DM_Motor_SoftStart(DM4340, 3, 3);
}


void joint_up_lim()
{
	char f1=0;
    if (joint_data.tgt_angle[1] >= backarm_lim)
    {
        joint_data.tgt_angle[1] = joint_data.tgt_angle[1] - 0.008;
    }
    else	f1=f1|0b00000001;
    if (joint_data.tgt_angle[2] >= forearm_lim)
    {
        joint_data.tgt_angle[2] = joint_data.tgt_angle[2] - 0.008;
    }
    else f1=f1|0b00000010;
		if(f1==0b00000011)	init_flag = 1;//抬完臂
}

void joint_down_lim()
{
	char f1=0;
    if (joint_data.tgt_angle[1] < 0)
    {
        joint_data.tgt_angle[1] = (joint_data.tgt_angle[1] + 0.001) > 0 ? 0 : (joint_data.tgt_angle[1] + 0.001);
    }
    else	f1=f1|0b00000001;
    if (joint_data.tgt_angle[2] < 0)
    {
        joint_data.tgt_angle[2] = (joint_data.tgt_angle[2] + 0.008) > 0 ? 0 : (joint_data.tgt_angle[2] + 0.008);
    }
    else f1=f1|0b00000010;
		if(f1==0b00000011)	init_flag = 3;//降完臂
}


void joint_callback()
{
    joint_data.tgt_angle[1] += ((float)dbus_ctrl_data.channel.CH[0] - 1024.0f)*0.001/680.0f;
    joint_data.tgt_angle[2] += ((float)dbus_ctrl_data.channel.CH[1] - 1024.0f)*0.004/680.0f;

    if (joint_data.tgt_angle[1] < BACKARM_LIM) joint_data.tgt_angle[1] = BACKARM_LIM;
    if (joint_data.tgt_angle[1] > 0.0f) joint_data.tgt_angle[1] = 0.0f;

    if (joint_data.tgt_angle[2] < FOREARM_LIM) joint_data.tgt_angle[2] = FOREARM_LIM;
    if (joint_data.tgt_angle[2] > 0.0f) joint_data.tgt_angle[2] = 0.0f;
	/*以下为初始化*/
	if(init_flag!=3){
		if(init_flag==0)
			joint_up_lim();
		else if(init_flag==2)
			joint_down_lim();}

}


void joint_exe()
{
   joint_callback();
   mit_ctrl(DM4340, 0x05, joint_data.tgt_angle[1], 0, 40.0, 1.1, 0);
   mit_ctrl(DM4340, 0x04, joint_data.tgt_angle[2], 0, 25.0, 1, 0);
   mit_ctrl(DM4340, 0x03, joint_data.tgt_angle[0], 0, 10.0, 0.2, 0);
}
