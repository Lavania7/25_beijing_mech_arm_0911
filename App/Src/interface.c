#include "interface.h"
#include "can.h"
#include "dbus.h"
Interface_gimbal_to_chassis gimbal_to_chassis={0};
int vx,vy,vz;
void interface_callback(CAN_RxHeaderTypeDef* rx_header, uint8_t* data)
{
	if (rx_header->StdId == 0x111)
	{
		gimbal_to_chassis.Vx = data[0] | (data[1] << 8);
		gimbal_to_chassis.Vy = data[2] | (data[3] << 8);
		gimbal_to_chassis.Vw = data[4] | (data[5] << 8);
		gimbal_to_chassis.power_percentage = data[6] | (data[7] << 8);
		//HAL_IWDG_Refresh(&hiwdg);
	}
}

uint8_t gimbal_data_to_chassis()
{
  uint8_t mode = 1;
	uint8_t data[8] = {0};
	int Vx=(dbus_ctrl_data.channel.CH[2]-0x400)*4;
	int Vy=(dbus_ctrl_data.channel.CH[3]-0x400)*4;
	int Vw=(dbus_ctrl_data.channel.rolling_wheel-0x400)*6;
	vx=Vx;
	vz=Vw;
	data[0] = Vx;
	data[1] = Vx >> 8;
	data[2] = Vy;
	data[3] = Vy >> 8;
	data[4] = Vw;
	data[5] = Vw >> 8;
	uint32_t CAN_TX_BOX0;
	CAN_TxHeaderTypeDef tx_header;
	tx_header.StdId = 0x111;
	tx_header.IDE = CAN_ID_STD;
	tx_header.RTR = CAN_RTR_DATA;
	tx_header.DLC = 8;
	tx_header.TransmitGlobalTime = DISABLE;
	//static uint16_t xx;
	//xx = HAL_CAN_GetTxMailboxesFreeLevel(&hcan1);
	mode = HAL_CAN_AddTxMessage(&hcan2, &tx_header, data, &CAN_TX_BOX0);
	return mode;
}
