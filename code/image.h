#ifndef CODE_IMAGE_H_
#define CODE_IMAGE_H_

#include "zf_common_headfile.h"

#define LCDH MT9V03X_H
#define LCDW MT9V03X_W

typedef struct
{
  //图像信息
  uint8 Threshold;          //二值化阈值
  uint32 Threshold_static;  //二值化静态下限
  uint8 Threshold_detach;   //阳光算法分割阈值
}ImageStatustypedef;

extern ImageStatustypedef ImageStatus;                    //图像的全局变量
extern uint8 Pixle[LCDH][LCDW];              //用于处理的二值化图像

extern uint8 center_x1;//返回白色区域的x,y坐标
extern uint8 center_y1;//返回白色区域的x,y坐标
extern uint8 center_x2;//返回白色区域的x,y坐标
extern uint8 center_y2;//返回白色区域的x,y坐标

extern uint8_t findflag;

extern int8 X_Error;
extern int16 distance_err;//光点距离

extern uint8 point_center_x;//x坐标
extern uint8 point_center_y;//y坐标
extern float err;

extern int Goal_dis;//目标距离
extern int centerx;

void ImageProcess(void);
#endif
