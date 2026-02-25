#include "Menu.h"

uint16_t cursor=0;//光标
uint8_t page_select=0;//页面

int mode = 0;
/*****************PID参数相关菜单**********************/
void set_P(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            dircontrol_pid.kp+=0.05;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            dircontrol_pid.kp-=0.05;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_float(60,5,dircontrol_pid.kp,3,2);
        ips200_show_string(2,20, "e_KP");//变量名
        ips200_show_string(2,35, "+      ->key1");//数值加
        ips200_show_string(2,50,"-      ->key2");//数值减
        ips200_show_string(2,65,"break  ->key3");//退出
    }
}
void set_D(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            dircontrol_pid.kd+=0.10;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            dircontrol_pid.kd-=0.10;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_float(60,5,dircontrol_pid.kd,3,2);
        ips200_show_string(2,20, "e_KD");//变量名
        ips200_show_string(2,35, "+      ->key1");//数值加
        ips200_show_string(2,50,"-      ->key2");//数值减
        ips200_show_string(2,65,"break  ->key3");//退出
    }
}

void set_GK_d(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            ERROR_steer_Groy_kd+=0.02;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            ERROR_steer_Groy_kd-=0.02;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_float(60,5,ERROR_steer_Groy_kd,3,2);
        ips200_show_string(2,20, "GKd");//变量名
        ips200_show_string(2,35, "+      ->key1");//数值加
        ips200_show_string(2,50,"-      ->key2");//数值减
        ips200_show_string(2,65,"break  ->key3");//退出
    }
}

void set_chasu(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            Kp+=1;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            Kp-=1;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_float(60,5,Kp,3,2);
        ips200_show_string(2,20, "Kp");//变量名
        ips200_show_string(2,35, "+      ->key1");//数值加
        ips200_show_string(2,50,"-      ->key2");//数值减
        ips200_show_string(2,65,"break  ->key3");//退出
    }
}

void set_out_in_P(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            ERROR_dis.Kp+=0.1;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            ERROR_dis.Kp-=0.1;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_float(60,5,ERROR_dis.Kp,3,2);
        ips200_show_string(2,20, "o_KP");//变量名
        ips200_show_string(2,35, "+      ->key1");//数值加
        ips200_show_string(2,50,"-      ->key2");//数值减
        ips200_show_string(2,65,"break  ->key3");//退出
    }
}
void set_out_in_D(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            ERROR_dis.Kd+=0.1;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            ERROR_dis.Kd-=0.1;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_float(60,5,ERROR_dis.Kd,3,2);
        ips200_show_string(2,20, "o_KD");//变量名
        ips200_show_string(2,35, "+      ->key1");//数值加
        ips200_show_string(2,50,"-      ->key2");//数值减
        ips200_show_string(2,65,"break  ->key3");//退出
    }
}

void set_dis_Kp_TWO(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            ERROR_dis.Kp_2+=0.01;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            ERROR_dis.Kp_2-=0.01;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_float(60,5,ERROR_dis.Kp_2,3,2);
        ips200_show_string(2,20, "kp_two");//变量名
        ips200_show_string(2,35, "+      ->key1");//数值加
        ips200_show_string(2,50,"-      ->key2");//数值减
        ips200_show_string(2,65,"break  ->key3");//退出
    }
}

//Kp_2

void set_steer_Kp_TWO(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            ERROR_steer_Kp2+=0.01;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            ERROR_steer_Kp2-=0.01;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_float(60,5,ERROR_steer_Kp2,3,2);
        ips200_show_string(2,20, "kp_two");//变量名
        ips200_show_string(2,35, "+      ->key1");//数值加
        ips200_show_string(2,50,"-      ->key2");//数值减
        ips200_show_string(2,65,"break  ->key3");//退出
    }
}

void Menu_PID(void)
{
    ips200_clear();
    cursor=20;
    page_select=1;
    while(1)
    {
        //光标下移
        if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            cursor+=15;
            page_select++;
            //限幅
            if(cursor>=225)     cursor=225;
            if(page_select>=15) page_select=15;
            ips200_clear();
        }
        //光标上移
        if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            cursor-=15;
            page_select--;
            //限幅
            if(cursor<=15)     cursor=15;
            if(page_select<=1) page_select=1;
            ips200_clear();
        }
        //进入选项
        if(gpio_get_level(KEY_4)==0)
        {
            while(gpio_get_level(KEY_4)==0);
            ips200_clear();
            if(page_select==1)
            {
                break;
            }
            else if(page_select==2)
            {
                set_chasu();   //舵机
            }
            else if(page_select==3)
            {
                set_P();   //舵机
            }
            else if(page_select==4)
            {
                set_D();
            }
            else if(page_select==5)
            {
                set_GK_d();
            }
            else if(page_select==6)
            {
                set_out_in_P();  //距离环
            }
            else if(page_select==7)
            {
                set_out_in_D();
            }
            else if(page_select==7)
            {
                set_dis_Kp_TWO();
            }
            else if(page_select==8)
            {
                set_steer_Kp_TWO();
            }
        }

        ips200_show_string(60,5,"PID MENU");//显示标题
        ips200_show_string(0,cursor,">");//显示光标
        ips200_show_string(8,20,"break");//1
        ips200_show_string(8,35,"ste_chasu");//1
        ips200_show_string(8,50,"set_P");//2
        ips200_show_string(8,65,"set_D");//3
        ips200_show_string(8,80,"set_GKd");//9
        ips200_show_string(8,95,"set_chasu");//9
        ips200_show_string(8,110,"set_out_in_P");//4
        ips200_show_string(8,125,"set_out_in_D");//5
        ips200_show_string(8,140,"set_dis_Kp_TWO");//6
        ips200_show_string(8,155,"set_steer_Kp_TWO");//7
//        ips200_show_string(8,125,"set pid mode");//8
//        ips200_show_string(8,140,"set GKd");//9
    }
}
/*****************速度相关菜单**********************/
void my_set_speed(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            Speed_Goal+=5;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            Speed_Goal-=5;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_int(60,5,Speed_Goal,3);
        ips200_show_string(2,20, "Speed_Goal");//显示标题
        ips200_show_string(2,35, "+      ->key1");//数值加
        ips200_show_string(2,45, "-      ->key2");//数值减
        ips200_show_string(2,60, "break  ->key3");//退出
    }
}

void my_set_distance(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            Goal_dis+=1;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            Goal_dis-=1;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_int(60,5,Goal_dis,3);
        ips200_show_int(60,45,distance_err,3);
        ips200_show_string(2,20, "variance_init");//显示标题
        ips200_show_string(2,35, "+      ->key1");//数值加
        ips200_show_string(2,45, "-      ->key2");//数值减
        ips200_show_string(2,60, "break  ->key3");//退出
    }
}

void my_set_center(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            centerx+=1;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            centerx-=1;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_int(60,5,centerx,3);
        ips200_show_int(60,45,X_Error,3);
        ips200_show_string(2,20, "CENTER_X");//显示标题
        ips200_show_string(2,35, "+      ->key1");//数值加
        ips200_show_string(2,45, "-      ->key2");//数值减
        ips200_show_string(2,60, "break  ->key3");//退出
    }
}

void Menu_speed(void)
{
    ips200_clear();
    cursor=20;
    page_select=1;
    while(1)
    {
        //光标下移
        if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            cursor+=15;
            page_select++;
            //限幅
            if(cursor>=225)     cursor=225;
            if(page_select>=15) page_select=15;
            ips200_clear();
        }
        //光标上移
        if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            cursor-=15;
            page_select--;
            //限幅
            if(cursor<=15)     cursor=15;
            if(page_select<=1) page_select=1;
            ips200_clear();
        }
        //进入选项
        if(gpio_get_level(KEY_4)==0)
        {
            while(gpio_get_level(KEY_4)==0);
            ips200_clear();
            if(page_select==1)
            {
                break;
            }
            else if(page_select==2)
            {
                my_set_speed();
            }
            else if(page_select==3)
            {
                my_set_distance(); // 车距
            }
            else if(page_select==4)
            {
                my_set_center(); // 中心舵机
            }
        }
        ips200_show_string(60,5,"speed MENU");//显示标题
        ips200_show_string(0,cursor,">");//显示光标
        ips200_show_string(8,20,"break");//1
        ips200_show_string(8,35,"set speed");//2
        ips200_show_string(8,50,"set_variance");//3
        ips200_show_string(8,65,"set_center");//4
        ips200_show_string(8,80,"set_thresh");//5
    }
}

void set_fuya(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            wushua_set+=10;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            wushua_set-=10;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_int(2,20,wushua_set,3);
        ips200_show_string(2,35, "fuya");//变量名
        ips200_show_string(2,50, "+     ->key1");//数值加
        ips200_show_string(2,65, "-     ->key2");//数值减
        ips200_show_string(2,80, "break ->key3");//退出
    }
}

void Menu_fuya(void)
{
    ips200_clear();
    cursor=20;
    page_select=1;
    while(1)
    {
        //光标下移
        if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            cursor+=15;
            page_select++;
            //限幅
            if(cursor>225)     cursor=225;
            if(page_select>=15) page_select=15;
            ips200_clear();
        }
        //光标上移
        if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            cursor-=15;
            page_select--;
            //限幅
            if(cursor<=15)     cursor=15;
            if(page_select<=1) page_select=1;
            ips200_clear();
        }
        //进入选项
        if(gpio_get_level(KEY_4)==0)
        {
            while(gpio_get_level(KEY_4)==0);
            ips200_clear();
            if(page_select==1)
            {
                break;
            }
            if(page_select==2)
            {
                set_fuya();
            }
        }
        ips200_show_string(60,5,"image fuya");//显示标题
        ips200_show_string(0,cursor,">");//显示光标
        ips200_show_string(8,20,"break");//1
        ips200_show_string(8,35,"fuya");//2
    }
}

void set_xishu(void)
{
    while(1)
    {
        if(gpio_get_level(KEY_1)==0)
        {
            while(gpio_get_level(KEY_1)==0);
            xishu+=0.05;
        }
        else if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            xishu-=0.05;
        }
        else if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            ips200_clear();
            break;
        }
        ips200_show_float(2,20,xishu,1,2);
        ips200_show_string(2,35, "xishu");//变量名
        ips200_show_string(2,50, "+     ->key1");//数值加
        ips200_show_string(2,65, "-     ->key2");//数值减
        ips200_show_string(2,80, "break ->key3");//退出
    }
}

void Menu_xishu(void)
{
    ips200_clear();
    cursor=20;
    page_select=1;
    while(1)
    {
        //光标下移
        if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            cursor+=15;
            page_select++;
            //限幅
            if(cursor>225)     cursor=225;
            if(page_select>=15) page_select=15;
            ips200_clear();
        }
        //光标上移
        if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            cursor-=15;
            page_select--;
            //限幅
            if(cursor<=15)     cursor=15;
            if(page_select<=1) page_select=1;
            ips200_clear();
        }
        //进入选项
        if(gpio_get_level(KEY_4)==0)
        {
            while(gpio_get_level(KEY_4)==0);
            ips200_clear();
            if(page_select==1)
            {
                break;
            }
            if(page_select==2)
            {
                set_xishu();
            }
        }
        ips200_show_string(60,5,"image xishu");//显示标题
        ips200_show_string(0,cursor,">");//显示光标
        ips200_show_string(8,20,"break");//1
        ips200_show_string(8,35,"xishu");//2
    }
}

/*****************主菜单**********************/
void Menu_main(void)
{
    ips200_clear();
    cursor=20;
    page_select=1;
    while(1)
    {
        //光标下移
        if(gpio_get_level(KEY_3)==0)
        {
            while(gpio_get_level(KEY_3)==0);
            cursor+=15;
            page_select++;
            //限幅
            if(cursor>=225)     cursor=225;
            if(page_select>=15) page_select=15;
            ips200_clear();
        }
        //光标上移
        if(gpio_get_level(KEY_2)==0)
        {
            while(gpio_get_level(KEY_2)==0);
            cursor-=15;
            page_select--;
            //限幅
            if(cursor<=15)     cursor=15;
            if(page_select<=1) page_select=1;
            ips200_clear();
        }
        //进入选项
        if(gpio_get_level(KEY_4)==0)
        {
            while(gpio_get_level(KEY_4)==0);
            ips200_clear();
            if(page_select==1)
            {
                break;
            }
            else if(page_select==2)
            {
                Menu_PID();
            }
            else if(page_select==3)
            {
                Menu_speed();
            }
            else if(page_select==4)
            {
                Menu_fuya();
            }
            else if(page_select==5)
            {
                Menu_xishu();
            }
        }
        ips200_show_string(60,5,"MENU");//显示标题
        ips200_show_string(0,cursor,">");//显示光标
        ips200_show_string(8,20,"break");//1
        ips200_show_string(8,35,"Menu_PID");//2
        ips200_show_string(8,50,"Menu_speed");//4
        ips200_show_string(8,65,"Menu_fuya");//4
        ips200_show_string(8,80,"Menu_xishu");//4
    }
}


