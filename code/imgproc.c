/*
 * imgproc.c
 *
 *  Created on: 2025年1月2日
 *      Author: yjq31
 */
#include"imgproc.h"

IFX_ALIGN(4) uint8 Pixle[LCDH][LCDW];              //用于处理的二值化图像

int light_up_x = 0;
int light_up_y = 0;
int light_down_x = 0;
int light_down_y = 0;
int centern_y = 0;
int centern_x = 0;
int findflag = 0;

int light_up_x1 = 0;
int light_up_y1 = 0;
int light_down_x1 = 0;
int light_down_y1 = 0;
int centern_y1 = 0;
int centern_x1 = 0;

void binimage(){
    int thres=50;
//    if (thres < 60)
//        thres = 60;
    uint8 i, j = 0;
    for(i=0;i<LCDH;i++)
    {
        for(j=0;j<LCDW;j++)
        {
            if(mt9v03x_image[i][j] >= thres)
            {
                Pixle[i][j]=255;
            }
            else
            {
                Pixle[i][j]=0;
            }
        }
    }

}


void findlight(){
    //重置坐标
    int found_up = 0;   // 标记是否找到上点
    int found_down = 0; // 标记是否找到下点
    //从左向右找，找到一个等于255的点停止
    for(int i = 0; i < LCDW; i++){
        for(int j = 0; j<LCDH; j++){
            if(Pixle[j][i] >= 255)
            {
                light_up_x = i;
                light_up_y = j;
                found_up = 1;
                break;  // 找到后跳出内层循环
            }
        }
        if(found_up)break;  // 如果已经找到，跳出外层循环
    }
    //从右向左找，找到一个等于255的点停止
    for(int i = LCDW-1; i >= 0; i--){
        for(int j = 0; j<LCDH; j++){
            if(Pixle[j][i] >= 255)
            {
                light_down_x = i;
                light_down_y = j;
                found_down = 1;
                break;  // 找到后跳出内层循环
            }
        }
        if(found_down)break;  // 如果已经找到，跳出外层循环
    }

//
//    if(light_up_x!=0 && light_down_y-light_up_y > 10){
//           light_up_x1 = light_up_x;
//           light_up_y1 = light_up_y;
//           light_down_x1 = light_down_x;
//           light_down_y1 = light_down_y;
//    }
//    else if(light_up_x==0 || light_down_y-light_up_y <= 10)
//    {
//        light_up_x = light_up_x1;
//        light_up_y = light_up_y1;
//        light_down_x = light_down_x1;
//        light_down_y = light_down_y1;
//    }

    centern_y = light_down_y;
    centern_x = (light_down_x+light_up_x)/2;
    findflag = (found_up && found_down) ? 1 : 0;
}
