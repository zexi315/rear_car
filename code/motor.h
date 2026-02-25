#ifndef CODE_MOTOR_H_
#define CODE_MOTOR_H_
#include "zf_common_headfile.h"
#define Steer_GPIO          (ATOM1_CH1_P33_9)//舵机引脚
typedef struct PID
{
    float   Kp;            // 比例常数
    float   Ki;            // 积分常数
    float   Kd;            // 微分常数
    float   Kp_2;          //二次项KP
    float   Groy_kd;       //陀螺仪角速度
    float   kp_m;          // 比例常数的最大值
    float   kd_m;          // 微分常数的最大值
    float   Current_Error; // 当前误差
    float   Last_Error;    // Error[-1]
    float   Pre_Error;     // Error[-2]
} PID;

extern void steer_control(void);
extern void motor_control(void);
extern void get_dis_Err(void);
extern void motor_control(void);

extern PID ERROR_dis;

extern int16 Speed_Goal;
extern int16 target_speed;

extern int Err_dis;
extern float Err_chasu;
extern float xishu;
extern float Kp;

#endif
