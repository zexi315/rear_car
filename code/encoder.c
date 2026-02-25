/*
 * encoder.c
 *
 *  Created on: 2025年1月2日
 *      Author: yjq31
 */
#include"zf_common_headfile.h"

// left
#define ENCODER1_QTIMER        TIM5_ENCODER
#define ENCODER1_A            TIM5_ENCODER_CH1_P10_3
#define ENCODER1_B            TIM5_ENCODER_CH2_P10_1
// right
#define ENCODER2_QTIMER        TIM2_ENCODER
#define ENCODER2_A            TIM2_ENCODER_CH1_P33_7
#define ENCODER2_B            TIM2_ENCODER_CH2_P33_6


void encoder_init(void) {
    encoder_dir_init(ENCODER1_QTIMER, ENCODER1_A, ENCODER1_B);
    encoder_dir_init(ENCODER2_QTIMER, ENCODER2_A, ENCODER2_B);
}

float low_pass = 0.5;

void encoder_get(void) {
    motor_l.encoder_raw = -encoder_get_count(ENCODER1_QTIMER) / 2.;
    //编码器 低通滤波
    motor_l.encoder_speed = motor_l.encoder_speed * low_pass + motor_l.encoder_raw * (1 - low_pass);
    motor_l.total_encoder += motor_l.encoder_raw;
    encoder_clear_count(ENCODER1_QTIMER);

    motor_r.encoder_raw = encoder_get_count(ENCODER2_QTIMER) / 2.;
    motor_r.encoder_speed = motor_r.encoder_speed * low_pass + motor_r.encoder_raw * (1 - low_pass);
    motor_r.total_encoder += motor_r.encoder_raw;
    encoder_clear_count(ENCODER2_QTIMER);
}



