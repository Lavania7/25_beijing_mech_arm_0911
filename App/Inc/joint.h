#ifndef __JOINT_H
#define __JOINT_H

typedef struct __joint_dataTypeDef
{
    float tgt_angle[3];

}joint_dataTypeDef;

extern char init_flag;

void joint_init();

void joint_exe();


#endif 
