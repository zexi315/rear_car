/*
 * imgproc.h
 *
 *  Created on: 2025年1月2日
 *      Author: yjq31
 */

#ifndef CODE_IMGPROC_H_
#define CODE_IMGPROC_H_
#include"zf_common_headfile.h"

#define LCDH 120
#define LCDW 188
extern uint8 Pixle[LCDH][LCDW];              //二值化图像

extern int light_up_x;
extern int light_up_y;
extern int light_down_x;
extern int light_down_y;
extern int centern_y;
extern int centern_x;
extern int findflag;
void binimage(void);  //二值化图像
void findlight(void); //找灯

#endif /* CODE_IMGPROC_H_ */
