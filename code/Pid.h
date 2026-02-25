/*
 * Pid.h
 *
 *  Created on: 2025年1月2日
 *      Author: yjq31
 */

#ifndef CODE_PID_H_
#define CODE_PID_H_
#include"zf_common_headfile.h"
//宏定义
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MINMAX(input, low, upper) MIN(MAX(input, low), upper)
typedef struct {
    float kp;    //P
    float ki;    //I
    float kd;    //D
    float i_max; //integrator_max
    float p_max; //integrator_max
    float d_max; //integrator_max

    float low_pass;

    float out_p;
    float out_i;
    float out_d;

    float error;
    float pre_error;
    float pre_pre_error;
} pid_param_t;

#define PID_CREATE(_kp, _ki, _kd, _low_pass, max_p, max_i, max_d) \
    {                                    \
        .kp = _kp,                       \
        .ki = _ki,                       \
        .kd = _kd,                       \
        .low_pass = _low_pass,           \
        .out_p = 0,                      \
        .out_i = 0,                      \
        .out_d = 0,                      \
        .p_max = max_p,                  \
        .i_max = max_i,                  \
        .d_max = max_d,                  \
    }

// PID_Init函数的声明
pid_param_t PID_Init(float _kp, float _ki, float _kd, float _low_pass, float max_p, float max_i, float max_d);
//函数声明
float pid_solve(pid_param_t *pid, float error);
float increment_pid_solve(pid_param_t *pid, float error);
float PD_solve(pid_param_t *pid, float error);
#endif /* CODE_PID_H_ */
