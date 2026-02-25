/*
 * Init.c
 *
 *  Created on: 2025年1月2日
 *      Author: yjq31
 */
#include"zf_common_headfile.h"

void init_all()
{

//    system_delay_ms(1000);

    ips200_init(IPS200_TYPE_PARALLEL8);

    mt9v03x_init();

    ips200_show_string(0,0,"Cm init done");
//    system_delay_ms(1000);

    imu660ra_init();

    smotor_init();
    ips200_show_string(0,1,"IN init done");
//    system_delay_ms(1000);

    motor_init();
    ips200_show_string(0,2,"Mt init done");
//    system_delay_ms(1000);

    pwm_init(ATOM1_CH7_P02_7,50,500);
    pwm_init(ATOM1_CH6_P02_6,50,500);

    encoder_init();
    ips200_show_string(0,3,"EN init done");

    seekfree_assistant_interface_init(SEEKFREE_ASSISTANT_WIFI_SPI);//逐飞助手

    system_delay_ms(1000);
    ips200_show_string(0,4,"Ready to go.");
    system_delay_ms(1000);
    ips200_clear();
}

void PIT_init()
{
    pit_ms_init(CCU60_CH0, 5);//5ms中断
    pit_ms_init(CCU60_CH1, 5);//20ms中断
}


