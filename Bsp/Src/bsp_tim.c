#include "bsp_tim.h"
#include "tim.h"
#include "dial.h"
#include "M3508.h"
#include "omni_wheel.h"
#include "dbus.h"
#include "sucker.h"
#include "joint.h"
#include "interface.h"

void bsp_tim_init()
{
	HAL_TIM_Base_Start_IT(&htim2);
	HAL_TIM_Base_Start_IT(&htim3);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM2)
  {
		if(dbus_ctrl_data.channel.s2==1)
 			motor_3508_torque_ctrl(&M3508_Motor, 3, 0.5, DJI_M2006);
		else if(dbus_ctrl_data.channel.s2==2)
			motor_3508_torque_ctrl(&M3508_Motor, 3, -0.5, DJI_M2006);
		else if(dbus_ctrl_data.channel.s2==3)
			M3508_Motor.cmd_buffer[3]=0;
		
		
		if(dbus_ctrl_data.channel.s1==1||init_flag != 3||dbus_ctrl_data.channel.s1==0)
			sucker_exe();
		else 
		{
			rm_motor_cmd_refresh(&(M3508_Motor.RM_CAN), M3508_Motor.cmd_buffer[0], M3508_Motor.cmd_buffer[1], M3508_Motor.cmd_buffer[2], M3508_Motor.cmd_buffer[3]);
			rm_motor_send_msg(&(M3508_Motor.RM_CAN));
		}
      joint_exe();
		if(dbus_ctrl_data.channel.s1==3&&init_flag == 3)
		  gimbal_data_to_chassis(); 
  }
  
  if(htim->Instance == TIM3)
  {
	    HAL_GPIO_TogglePin(GPIOH,GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12);
  }   
}
