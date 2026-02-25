/*
 * Control.c
 *
 *  Created on: 2025年1月2日
 *      Author: yjq31
 */
#include"zf_common_headfile.h"

int stop=0;

void motor_init() {
    pwm_init  (MOTOR1_PWM1, 17000,0);                             //左PWM通道L_EN_PWM，初始化频率为100KHZ，占空比初始化为0
    pwm_init  (MOTOR2_PWM1, 17000,0);                             //右PWM通道R_EN_PWM，初始化频率为100KHZ，占空比初始化为0
    gpio_init (MOTOR1_PWM2, GPO, 1, GPO_PUSH_PULL);
    gpio_init (MOTOR2_PWM2, GPO, 1, GPO_PUSH_PULL);
}

// 角度转对应占空比
int16 servo_duty(float angle) {
    return (angle * 2 / 180 + 0.5) * PWM_DUTY_MAX * SERVO_FREQ / 1000;
}

void smotor_init() {
    pwm_init(SMOTOR1_PIN, SERVO_FREQ, servo_duty(SMOTOR1_CENTER));

}

float angle = 0;
int8 error = 0;
int8 angle_d = 0;

//0.25 0 2.2 imu 0
//0.3 0 3 imu 0
//100 不变 0
pid_param_t dircontrol_pid = PID_CREATE(0.7,0,3.5,0,20000,20000,20000);  //
float ERROR_steer_Kp2=0;

float ERROR_steer_Groy_kd = 0;

int16 imu_z = 0;

void steer_control(){


    angle = PD_solve(&dircontrol_pid,X_Error)
           + ERROR_steer_Kp2* X_Error*abs(X_Error)
           + ERROR_steer_Groy_kd  * imu_z;

    angle_d = SMOTOR1_CENTER - angle;
    angle_d = MINMAX(angle_d, 76, 102);
    pwm_set_duty(SMOTOR1_PIN,servo_duty(angle_d));
}

motor_param_t motor_l = MOTOR_CREATE(20, 63, 0.6, 0, 5000, 500, 600, 0, MOTOR_PWM_DUTY_MAX, MOTOR_PWM_DUTY_MAX, MOTOR_PWM_DUTY_MAX);
motor_param_t motor_r = MOTOR_CREATE(20, 63, 0.6, 0, 5000, 500, 600, 0, MOTOR_PWM_DUTY_MAX, MOTOR_PWM_DUTY_MAX, MOTOR_PWM_DUTY_MAX);

int lim_pwm = 5000;

int wushua_delay_start=0;
int wushua_delay_end;
uint16 wu_speed;
float wushua_set=500;

void motor_control(){

    if(findflag == 0)
    {
        motor_l.target_speed = 0;
        motor_r.target_speed = 0;
    }

    float error1 = (motor_l.target_speed - motor_l.encoder_speed);
    motor_l.duty += (int)increment_pid_solve(&motor_l.pid, error1);
    float error2 = (motor_r.target_speed - motor_r.encoder_speed);
    motor_r.duty += (int)increment_pid_solve(&motor_r.pid, error2);

//  motor_l.duty = 2000 ;
//  motor_r.duty = 2000 ;

    if(motor_l.duty>lim_pwm)
    {
        motor_l.duty=lim_pwm;
    }else if(motor_l.duty<-lim_pwm)
    {
        motor_l.duty=-lim_pwm;
    }
    if(motor_r.duty>lim_pwm)
    {
        motor_r.duty=lim_pwm;
    }else if(motor_r.duty<-lim_pwm)
    {
        motor_r.duty=-lim_pwm;
    }

    if(findflag == 0){

        pwm_set_duty(SMOTOR1_PIN,servo_duty(89));

        pwm_set_duty(MOTOR1_PWM1,0);
        gpio_set_level(MOTOR1_PWM2, 0);//01电机 ，D15,1反转，0正转
        pwm_set_duty(MOTOR2_PWM1,0);
        gpio_set_level(MOTOR2_PWM2, 0);//02右电机，D14,1反转，0正转

        if(wushua_delay_end<(wu_speed-500))wushua_delay_end++;

         pwm_set_duty(ATOM1_CH7_P02_7,wu_speed-wushua_delay_end);
         pwm_set_duty(ATOM1_CH6_P02_6,wu_speed-wushua_delay_end);

    }
    else if(stop == 1 ){

        pwm_set_duty(MOTOR1_PWM1,(motor_l.duty >= 0) ? motor_l.duty : -motor_l.duty);
        gpio_set_level(MOTOR1_PWM2, (motor_l.duty >= 0) ? 0 :1);//01电机 ，D15,1反转，0正转
        pwm_set_duty(MOTOR2_PWM1,(motor_r.duty >= 0) ? motor_r.duty : -motor_r.duty);
        gpio_set_level(MOTOR2_PWM2, (motor_r.duty >= 0) ? 0 :1);//02右电机，D14,1反转，0正转


        wushua_delay_end=0;
        wu_speed=wushua_set;

        if(wushua_delay_start<(wu_speed-500))wushua_delay_start++;//好像没用

        pwm_set_duty(ATOM1_CH7_P02_7,500+wushua_delay_start);
        pwm_set_duty(ATOM1_CH6_P02_6,500+wushua_delay_start);//无刷无极变速
    }
}




