#include "zf_common_headfile.h"

ImageStatustypedef ImageStatus;                    //图像的全局变量

//function : 计算数据绝对值并返回
float Absolute_value(float num)
{
    if (num < 0 ) num = -num;
    return num;
}
/*-------------------------------------------------------------------------------------------------------------------
  @brief     图像转存
-------------------------------------------------------------------------------------------------------------------*/
uint8 Image_Use[LCDH][LCDW];          //灰度图像
uint8 Pixle[LCDH][LCDW];              //用于处理的二值化图像
/*-------------------------------------------------------------------------------------------------------------------*/
void Transfer_Camera(void)//存储到一个新数组，后续处理（High为120，Width为188，刷新率为50）
{
    for(uint8 y=0; y<LCDH; y++)
    {
        for(uint8 x=0; x<LCDW; x++)
        {
            Image_Use[y][x] = mt9v03x_image[y][x];
        }
    }
}
/*-------------------------------------------------------------------------------------------------------------------
  @brief     图像二值化
-------------------------------------------------------------------------------------------------------------------*/
uint8_t findflag = 0;

void Get01change_dajin() {
//  ImageStatus.Threshold = Threshold_deal(Image_Use[0], LCDW, LCDH, ImageStatus.Threshold_detach);
    ImageStatus.Threshold = 50;
    uint8 i=0, j=0 ,bai= 0;
    for (i = 0; i < LCDH-1; i++)
        {
            for (j = 0; j < LCDW-1; j++)
            {
                if (Image_Use[i][j] >ImageStatus.Threshold)         //数值越大，显示的内容越多，较浅的图像也能显示出来
                {
                    Pixle[i][j] = 255;  //白
                    bai++;
                }
                else
                    Pixle[i][j] = 0;  //黑
            }
        }
    if(bai<=2)
    {
        findflag = 0;
    }
    else findflag = 1;
}

//mt9v03x_image[i][j]

void binimage(){

    int thres=50;
//    if (thres < 60)
//        thres = 60;
    uint8 i, j = 0;
    uint8 bai= 0;
    for(i=0;i<LCDH;i++)
    {
        for(j=0;j<LCDW;j++)
        {
            if(Image_Use[i][j] >= thres)
            {
                Pixle[i][j]=255;
                bai++;
            }
            else
            {
                Pixle[i][j]=0;
            }
        }
    }
    if(bai<=2)
    {
        findflag = 0;
    }
    else findflag = 1;

}

/*-------------------------------------------------------------------------------------------------------------------
  @brief     两点
-------------------------------------------------------------------------------------------------------------------*/
//初次找点所需变量
uint8 point_up_x=0;//上光点x坐标
uint8 point_up_y=0;//上光点y坐标
uint8 get_uppoint_flag=0;//找到上光电标志位

uint8 point_down_x=0;//下光点x坐标
uint8 point_down_y=0;//下光点y坐标
uint8 get_downpoint_flag=0;//找到下光电标志位

uint8 mid_y=0;//初步获取的y轴中心点
uint8 mid_x=0;//初步获取的x轴中心点
//二次找点所需变量
uint8 left_Boundary=0;//限定范围左
uint8 right_Boundary=LCDW-1;//限定范围右

int32_t total_white_pixels1 = 0;
int32_t sum_x1 = 0, sum_y1 = 0;

int32_t total_white_pixels2 = 0;
int32_t sum_x2 = 0, sum_y2 = 0;

uint8 center_x1=94;//返回白色区域的x,y坐标
uint8 center_y1=26;//返回白色区域的x,y坐标
uint8 center_x2=94;//返回白色区域的x,y坐标
uint8 center_y2=26;//返回白色区域的x,y坐标

/*-------------------------------------------------------------------------------------------------------------------*/
void find_infr_point(void)
{
    uint8 i,j;
    get_uppoint_flag=0;
    get_downpoint_flag=0;
    //从左到右，从上到下，找上白光点左上角
    for (i = 0; i <= LCDH-1; i++)
    {
        for (j = 0; j <= LCDW-1; j++)
        {
            if(Pixle[i][j]==255)//找到白光点
            {
                point_up_x=j;
                point_up_y=i;
                get_uppoint_flag=1;
                break;
            }
        }
        if(get_uppoint_flag==1)break;
    }
    //从左到右，从下到上，找下白光点左下角
    for (i = LCDH-1; i >= 0; i--)
    {
        for (j = 0; j<=LCDW-1; j++)
        {
            if(Pixle[i][j]==255)//找到白光点
            {
                point_down_x=j;
                point_down_y=i;
                get_downpoint_flag=1;
                break;
            }
        }
        if(get_downpoint_flag==1)break;
    }

    mid_y=(point_down_y+point_up_y)/2;//两个Y坐标中间值
    mid_x=(point_up_x+point_down_x)/2;//两个x坐标中间值
    //二次找点
    total_white_pixels1 = 0;
    sum_x1 = 0;
    sum_y1 = 0;

    total_white_pixels2 = 0;
    sum_x2 = 0;
    sum_y2 = 0;

    //更新边界(从中心点x左右15个像素点距离开始统计白点，缩短时间)
    //横坐标相差不大两个点才符合要求，才更新边界，否则就从图像左右两边统计
    left_Boundary=0;//限定范围左
    right_Boundary=LCDW-1;//限定范围右
    if(abs(point_up_x-point_down_x)<20)
    {
        left_Boundary=mid_x-15;
        right_Boundary=mid_x+15;
        //不能超出图像范围
        if(left_Boundary<=0)            left_Boundary=0;
        else if(left_Boundary>=LCDW-1)  left_Boundary=LCDW-1;
        if(right_Boundary<=0)           right_Boundary=0;
        else if(right_Boundary>=LCDW-1) right_Boundary=LCDW-1;
    }
    //从左到右，从上往中间，统计白色上光点
    for (i = 0;i < mid_y; i++)
    {
        for (j = left_Boundary; j<=right_Boundary; j++)
        {
            if(Pixle[i][j]==255)//找到白光点
            {
                sum_x1 += j;
                sum_y1 += i;
                total_white_pixels1++;
            }
        }
    }
    //从左到右，从下往中间，统计白色下光点
    for (i = mid_y; i <LCDH-1; i++)
    {
        for (j = left_Boundary; j<=right_Boundary; j++)
        {
            if(Pixle[i][j]==255)//找到白光点
            {
                sum_x2 += j;
                sum_y2 += i;
                total_white_pixels2++;
            }
        }
    }
    // 计算白色区域的中心点,若没找到就运行逐飞方案
    if(total_white_pixels1!=0)
    {
        center_x1 = sum_x1 / total_white_pixels1;  // x1 坐标的平均值
        center_y1 = sum_y1 / total_white_pixels1;  // y1 坐标的平均值
    }
    // 计算白色区域的中心点
    if( total_white_pixels2!=0)
    {
        center_x2 = sum_x2 / total_white_pixels2;  // x2 坐标的平均值
        center_y2 = sum_y2 / total_white_pixels2;  // y2 坐标的平均值
    }
}
/*-------------------------------------------------------------------------------------------------------------------
  @brief     求光点中心点
-------------------------------------------------------------------------------------------------------------------*/
uint8 point_center_x;//x坐标
uint8 point_center_y;//y坐标
int8 X_Error=0;
int16 distance_err=10;//光点距离
float err;
int Goal_dis=26;//目标距离19
int centerx=94;
/*-------------------------------------------------------------------------------------------------------------------*/
void get_center_point(void)
{
    point_center_x=(center_x1+center_x2)/2;
    point_center_y=(center_y1+center_y2)/2;
    X_Error=point_center_x-centerx;
    distance_err=(abs(center_y2+center_y1)/2) - Goal_dis;
}
void ImageProcess(void)
{
    Transfer_Camera();    //图像转存
//    binimage();
    Get01change_dajin();  //图像二值化    2.7ms
    find_infr_point();
    get_center_point();
}
