#include "motor.h"
#include "stdlib.h"

float steer_out=0;

int16 Speed_Goal = 105;
int16 target_speed = 0;


int Err_dis=0;
float Err_chasu=0;

//距离 PID
//80 3 0 10 1.1 0
//95 3.8 0 2 0.02
//100 3.8 0 2 0.02
struct PID ERROR_dis = {3.8,0,2,0.02,0};//位置式PID的Kp,Ki,Kd,kp2,imu_kd
//差速 PID
//80 18
//95 35
//100 35
//100 40
float Kp=30;

int16 Err_sum_dis=0;

float xishu=0.3;
float chasuxishu = 40;


void get_dis_Err(void)
{
    static int16 Err_ek1 = 0, Err_ek2 = 0;
    //保存上次误差
    Err_ek2 = Err_ek1;
    //更新本次误差
    Err_ek1 = distance_err;
    //计算位置式输出值
    Err_dis =  ERROR_dis.Kp    * Err_ek1              //P
             + ERROR_dis.Kd    * (Err_ek1 - Err_ek2)  //D
             + ERROR_dis.Kp_2  * Err_ek1*abs(Err_ek1);//p2


    Err_chasu =  Kp * angle;

    if(Err_chasu >= chasuxishu)
        Err_chasu = chasuxishu;
    else if(Err_chasu <= (-chasuxishu))
        Err_chasu = (-chasuxishu);

//    if(target_speed<Speed_Goal&&distance_err>(-2.5)&&distance_err<2.5){
//        Err_dis = 0;
//    }

    if(Err_chasu>0){
        motor_l.target_speed =  target_speed + Err_dis + xishu*Err_chasu;
        motor_r.target_speed =  target_speed + Err_dis - Err_chasu;
    }
    else if(Err_chasu<0){
        motor_l.target_speed =  target_speed + Err_dis + Err_chasu;
        motor_r.target_speed =  target_speed + Err_dis - xishu*Err_chasu;
    }
    else{
        motor_l.target_speed =  target_speed + Err_dis + Err_chasu;
        motor_r.target_speed =  target_speed + Err_dis - Err_chasu;
    }
//
//    motor_l.target_speed =  target_speed + Err_dis + Err_chasu;
//    motor_r.target_speed =  target_speed + Err_dis - Err_chasu;

}


