/*
 * Control.h
 *
 *  Created on: 2025年1月2日
 *      Author: yjq31
 */

#ifndef CODE_CONTROL_H_
#define CODE_CONTROL_H_

#include"zf_common_headfile.h"
#include"Pid.h"

typedef struct motor_param_t {
    float total_encoder;
    float target_encoder;
    float encoder_raw;
    float encoder_speed; //Measured speed
    float target_speed;
    int32_t duty;         //Motor PWM duty

    enum {
        MODE_NORMAL, MODE_BANGBANG, MODE_SOFT, MODE_POSLOOP,
    } motor_mode;

    pid_param_t pid;      //Motor PID param
    pid_param_t brake_pid;      //Motor PID param

} motor_param_t;


#define MOTOR_CREATE(ts, kp, ki, kd, brake_kp, brake_ki, brake_kd, low_pass, p_max, i_max, d_max)    \
    {                                           \
        .total_encoder = 0,                     \
        .encoder_speed = 0,                     \
        .target_speed = ts,                     \
        .motor_mode = MODE_NORMAL,              \
        .pid = PID_CREATE(kp, ki, kd, low_pass, p_max ,i_max ,d_max), \
        .brake_pid = PID_CREATE(brake_kp, brake_ki, brake_kd, low_pass, p_max ,i_max ,d_max), \
    }

extern motor_param_t motor_l, motor_r;
// left
#define MOTOR1_PWM1     ATOM0_CH0_P21_2
#define MOTOR1_PWM2     P21_3
// right
#define MOTOR2_PWM1     ATOM0_CH2_P21_4
#define MOTOR2_PWM2     P21_5
//#define MINMAX(x, l, u) MIN(MAX(x, l), u)
#define MOTOR_PWM_DUTY_MAX    500000
//舵机宏定义
#define SMOTOR1_CENTER  (89)
#define SMOTOR1_PIN     (ATOM2_CH0_P00_9)//舵机
#define SERVO_FREQ      (300)

//extern int stop;
//extern float target_speed;
//extern float Speed_Goal;
////目标点
//extern float SetPoint_x;  //舵机
//extern float SetPoint_y;   //电机

extern int stop;

//舵机PID
extern int16 imu_z;
extern float angle;
extern int8 angle_d;
//extern int diff;

extern pid_param_t dircontrol_pid;
extern float ERROR_steer_Groy_kd;
extern float ERROR_steer_Kp2;
extern float wushua_set;

int16 servo_duty(float angle);
void smotor_init(void);
void motor_init(void);
void motor_control(void);
void steer_control(void);


#endif /* CODE_CONTROL_H_ */
