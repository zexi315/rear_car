/*
 * Debug.c
 *
 *  Created on: 2025年1月2日
 *      Author: yjq31
 */

#include"zf_common_headfile.h"

/*
 *
 * 显示上下点坐标
 * 舵机打角
 */

uint16 light = 1;

void display()
{

    ips200_show_gray_image(0, 0,Pixle[0], LCDW, LCDH, LCDW, LCDH, 0); //0 45 85 115 160 190


    //center_x1 center_y1 center_x2 center_y2

    ips200_show_string(0,80,"c_x1:");
    ips200_show_uint(45,80,center_x1,3);

    ips200_show_string(0,100,"c_y1:");
    ips200_show_uint(45,100,center_y1,3);

    ips200_show_string(0,120,"c_x2:");
    ips200_show_uint(45,120,center_x2,3);

    ips200_show_string(0,140,"c_y2:");
    ips200_show_uint(45,140,center_y2,3);


    ips200_show_string(85,140,"xis:");
    ips200_show_float(115,140,xishu,1,2);


    ips200_show_string(85,80,"dis:");
    ips200_show_int(115,80,abs(center_y2+center_y1)/2,3);

    ips200_show_string(85,100,"Y_E:");
    ips200_show_int(115,100,distance_err,3);

    ips200_show_string(85,120,"X_E:");
    ips200_show_int(115,120,X_Error,3);

    ips200_show_string(160,80,"find:");
    ips200_show_int(200,80,findflag,3);

    ips200_show_string(160,100,"imu:");
    ips200_show_int(200,100,imu_z,3);

    ips200_show_string(160,120,"lgt:");
    ips200_show_uint(200,120,light,3);

    ips200_show_string(160,140,"stop:");
    ips200_show_uint(200,140,stop,3);


    ips200_show_string(0,160,"mode:");
    ips200_show_uint(40,160,mode,3);

    ips200_show_string(0,180,"speed:");
    ips200_show_uint(45,180,Speed_Goal,3);


    ips200_show_string(0,200,"s_p:");
    ips200_show_float(40,200,dircontrol_pid.kp,2,2);

    ips200_show_string(0,220,"s_d:");
    ips200_show_float(40,220,dircontrol_pid.kd,2,2);

    ips200_show_string(0,240,"s_p2:");
    ips200_show_float(40,240,ERROR_steer_Kp2,2,2);


    ips200_show_string(85,200,"d_p:");
    ips200_show_float(115,200,ERROR_dis.Kp,2,2);

    ips200_show_string(85,220,"d_d:");
    ips200_show_float(115,220,ERROR_dis.Kd,2,2);

    ips200_show_string(85,240,"dp2:");
    ips200_show_float(115,240,ERROR_dis.Kp_2,2,2);


    ips200_show_string(160,200,"Gkd:");
    ips200_show_float(190,200,ERROR_steer_Groy_kd,2,2);

    ips200_show_string(160,220,"cs:");
    ips200_show_int(190,220,Kp,3);

    ips200_show_string(160,240,"fy:");
    ips200_show_int(190,240,wushua_set,3);
}

void mode_select(){

    if(mode == 0){
        Speed_Goal=80;
        dircontrol_pid.kp=0.4;
        dircontrol_pid.kd=3.3;
        ERROR_steer_Kp2=0;
        ERROR_dis.Kp=3.8;
        ERROR_dis.Kd=2;
        ERROR_dis.Kp_2=0.02;
        ERROR_steer_Groy_kd=0;
        Kp=31;
        wushua_set=600;

    }else if(mode==1){
        Speed_Goal=90;
        dircontrol_pid.kp=0.43;
        dircontrol_pid.kd=3.5;
        ERROR_steer_Kp2=0;
        ERROR_dis.Kp=3.8;
        ERROR_dis.Kd=2;
        ERROR_dis.Kp_2=0.02;
        ERROR_steer_Groy_kd=0;
        Kp=38;
        wushua_set=700;

    }else if(mode==2){
        Speed_Goal=95;
        dircontrol_pid.kp=0.43;
        dircontrol_pid.kd=3.5;
        ERROR_steer_Kp2=0;
        ERROR_dis.Kp=3.8;
        ERROR_dis.Kd=2;
        ERROR_dis.Kp_2=0.02;
        ERROR_steer_Groy_kd=0;
        Kp=47;
        wushua_set=700;

    }else if(mode==3){
        Speed_Goal=100;
        dircontrol_pid.kp=0.53;
        dircontrol_pid.kd=4.3;
        ERROR_steer_Kp2=0;
        ERROR_dis.Kp=3.8;
        ERROR_dis.Kd=2;
        ERROR_dis.Kp_2=0.02;
        ERROR_steer_Groy_kd=0.03;
        Kp=85;
        wushua_set=700;
        xishu=0.5;

    }else if(mode==4){
        Speed_Goal=105;
        dircontrol_pid.kp=0.53;
        dircontrol_pid.kd=4.3;
        ERROR_steer_Kp2=0;
        ERROR_dis.Kp=3.8;
        ERROR_dis.Kd=2;
        ERROR_dis.Kp_2=0.02;
        ERROR_steer_Groy_kd=0.03;
        Kp=100;
        wushua_set=700;
        xishu=0.6;

    }else if(mode==5){
        Speed_Goal=115;
        dircontrol_pid.kp=0.52;
        dircontrol_pid.kd=4.3;
        ERROR_steer_Kp2=0;
        ERROR_dis.Kp=4;
        ERROR_dis.Kd=2.5;
        ERROR_dis.Kp_2=0.04;
        ERROR_steer_Groy_kd=0.03;
        Kp=100;
        wushua_set=800;
        xishu=0.6;

    }else if(mode==6){
        Speed_Goal=110;
        dircontrol_pid.kp=0.43;
        dircontrol_pid.kd=3.5;
        ERROR_steer_Kp2=0;
        ERROR_dis.Kp=3.8;
        ERROR_dis.Kd=2;
        ERROR_dis.Kp_2=0.03;
        ERROR_steer_Groy_kd=0.03;
        Kp=105;
        wushua_set=800;
        xishu=0.6;
    }
}

//void oscilloscope_debug1()   //放中断
//{
////        seekfree_assistant_oscilloscope_data.data[0] = centern_y;
////        seekfree_assistant_oscilloscope_data.data[1] = centern_x;
////        seekfree_assistant_oscilloscope_data.data[2] = findflag;
//        seekfree_assistant_oscilloscope_data.data[3] = motor_l.target_speed;
//        seekfree_assistant_oscilloscope_data.data[4] = motor_r.encoder_speed;
//        seekfree_assistant_oscilloscope_data.data[5] = target_speed;
//        seekfree_assistant_oscilloscope_data.data[6] = SetPoint_y;
//        seekfree_assistant_oscilloscope_data.channel_num = 7;
//
//        seekfree_assistant_oscilloscope_send(&seekfree_assistant_oscilloscope_data);
////        system_delay_ms(20);
//        seekfree_assistant_data_analysis();
//}
//

