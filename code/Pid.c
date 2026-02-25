/*
 * Pid.c
 *
 *  Created on: 2025年1月2日
 *      Author: yjq31
 */
#include"zf_common_headfile.h"
// PID_Init函数的定义
pid_param_t PID_Init(float _kp, float _ki, float _kd, float _low_pass, float max_p, float max_i, float max_d) {
    pid_param_t pid = {
        .kp = _kp,
        .ki = _ki,
        .kd = _kd,
        .low_pass = _low_pass,
        .out_p = 0,
        .out_i = 0,
        .out_d = 0,
        .p_max = max_p,
        .i_max = max_i,
        .d_max = max_d
    };
    return pid;
}

// 常规PID
float pid_solve(pid_param_t *pid, float error) {
    pid->out_d = (error - pid->out_p) * pid->low_pass + pid->out_d * (1 - pid->low_pass);
    pid->out_p = error;
    pid->out_i += error;

    if (pid->ki != 0) pid->out_i = MINMAX(pid->out_i, -pid->i_max / pid->ki, pid->i_max / pid->ki);

    return pid->kp * pid->out_p + pid->ki * pid->out_i + pid->kd * pid->out_d;
}

// 增量式PID
float increment_pid_solve(pid_param_t *pid, float error) {
    pid->out_d = MINMAX(pid->kd * (error - 2 * pid->pre_error + pid->pre_pre_error), -pid->d_max, pid->d_max);
    pid->out_p = MINMAX(pid->kp * (error - pid->pre_error), -pid->p_max, pid->p_max);
    pid->out_i = MINMAX(pid->ki * error, -pid->i_max, pid->i_max);

    pid->pre_pre_error = pid->pre_error;
    pid->pre_error = error;

    return pid->out_p + pid->out_i + pid->out_d;
}

float PD_solve(pid_param_t *pid, float error){

        pid->out_d = MINMAX(pid->kd * (error - pid->pre_error), -pid->d_max, pid->d_max);
        pid->out_p = MINMAX(pid->kp * error, -pid->p_max, pid->p_max);
        pid->out_i = MINMAX(pid->ki * error, -pid->i_max, pid->i_max);

        pid->pre_pre_error = pid->pre_error;
        pid->pre_error = error;

        return pid->out_p + pid->out_d;
}
