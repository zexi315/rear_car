#include "zf_common_headfile.h"
#pragma section all "cpu0_dsram"

#define WIFI_SSID_TEST          "ycj"
#define WIFI_PASSWORD_TEST      "88888888"                  // 如果需要连接的WIFI 没有密码则需要将 这里 替换为 NULL
#define TCP_TARGET_IP           "192.168.56.18"             // 连接目标的 IP
#define WIFI_SPI_TARGET_PORT          "8086"                      // 连接目标的端口
#define WIFI_LOCAL_PORT               "6666"                      // 本机的端口 0：随机  可设置范围2048-65535  默认 6666

// 图像备份数组，在发送前将图像备份再进行发送，这样可以避免图像出现撕裂的问题
uint8 image_copy[MT9V03X_H][MT9V03X_W];
uint8 aa=0;
int core0_main(void)
{
    clock_init();
    debug_init();
    // 此处编写用户代码 例如外设初始化代码等

////////////////////////////////////
//    while(wifi_spi_init(WIFI_SSID_TEST, WIFI_PASSWORD_TEST))
//        {
//            printf("\r\n connect wifi failed. \r\n");
//            system_delay_ms(100);                                                   // 初始化失败 等待 100ms
//        }
//
//        printf("\r\n module version:%s",wifi_spi_version);                          // 模块固件版本
//        printf("\r\n module mac    :%s",wifi_spi_mac_addr);                         // 模块 MAC 信息
//        printf("\r\n module ip     :%s",wifi_spi_ip_addr_port);                     // 模块 IP 地址
//
//
////        // zf_device_wifi_spi.h 文件内的宏定义可以更改模块连接(建立) WIFI 之后，是否自动连接 TCP 服务器、创建 UDP 连接
//        if(1 != WIFI_SPI_AUTO_CONNECT)                                              // 如果没有开启自动连接 就需要手动连接目标 IP
//        {
//            while(wifi_spi_socket_connect(                                          // 向指定目标 IP 的端口建立 TCP 连接
//                "TCP",                                                              // 指定使用TCP方式通讯
//                WIFI_SPI_TARGET_IP,                                                 // 指定远端的IP地址，填写上位机的IP地址
//                WIFI_SPI_TARGET_PORT,                                               // 指定远端的端口号，填写上位机的端口号，通常上位机默认是8080
//                WIFI_SPI_LOCAL_PORT))                                               // 指定本机的端口号
//            {
//                // 如果一直建立失败 考虑一下是不是没有接硬件复位
//                printf("\r\n Connect TCP Servers error, try again.");
//                system_delay_ms(100);                                               // 建立连接失败 等待 100ms
//            }
//        }
//////////////////////////////////
////初始化
    init_all();
    PIT_init();



// 如果要发送图像信息，则务必调用seekfree_assistant_camera_information_config函数进行必要的参数设置
// 如果需要发送边线则还需调用seekfree_assistant_camera_boundary_config函数设置边线的信息
//    seekfree_assistant_camera_information_config(SEEKFREE_ASSISTANT_MT9V03X, image_copy[0], MT9V03X_W, MT9V03X_H);
    // 逐飞助手初始化 数据传输使用高速WIFI SPI
    seekfree_assistant_interface_init(SEEKFREE_ASSISTANT_WIFI_SPI);

    // 如果要发送图像信息，则务必调用seekfree_assistant_camera_information_config函数进行必要的参数设置
    // 如果需要发送边线则还需调用seekfree_assistant_camera_boundary_config函数设置边线的信息


    seekfree_assistant_camera_information_config(SEEKFREE_ASSISTANT_MT9V03X, image_copy[0], LCDW, LCDH);
//    seekfree_assistant_camera_information_config(SEEKFREE_ASSISTANT_MT9V03X, image_copy_inv[0], RESULT_COL, RESULT_ROW);

    // 此处编写用户代码 例如外设初始化代码等
    cpu_wait_event_ready();
    while (TRUE)
    {

        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            system_delay_ms(25);
            Menu_main();
        }

        if(gpio_get_level(KEY_8)==0)
        {
            system_delay_ms(1000);
            stop = 1;
        }

        if(aa==0 && findflag == 1 && distance_err<3)
        {
//            target_speed+=10;
//            system_delay_ms(10);
//            if(target_speed>=Speed_Goal)
//            {
                aa=1;
                target_speed=Speed_Goal;
                stop = 1;
//            }
        }

        if(gpio_get_level(KEY_5)==0)
        {
            while(gpio_get_level(KEY_5)==0);
            system_delay_ms(25);
            light++;
        }

        if(gpio_get_level(KEY_6)==0)
        {
            while(gpio_get_level(KEY_6)==0);
            system_delay_ms(25);
            light--;
        }

        if(findflag == 0 || stop == 0){
            display();

            if(gpio_get_level(KEY_7)==0)
            {
                while(gpio_get_level(KEY_7)==0);
                mode++;
                if(mode>6){
                    mode=0;
                }
                mode_select();
            }
//            else{
//                ips200_clear();
//            }


        }
//        if(!gpio_get_level(KEY1))
//                {
//                    while(!gpio_get_level(KEY1));
//                    system_delay_ms(10);
//                    stop=1;
//                }



//            if(mt9v03x_finish_flag)
//            {
//                binimage();
//
//                mt9v03x_finish_flag = 0;
////                memcpy(image_copy[0], Pixle[0], (LCDH*LCDW));
//                findlight();
//                steer_control();
////                display1();
////                display_1();
//                // 发送图像
////                seekfree_assistant_camera_send();
//            }
    }
}

#pragma section all restore

