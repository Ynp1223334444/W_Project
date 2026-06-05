//
// Created by NH on 2026/5/21.
//
#include "stdio.h"
#include "math.h"
#include "stdint.h"
#include "pid.h"
extern PID Inner1;
extern PID Outer1;
extern PID Inner2;
extern PID Outer2;
#define D 180.0
#define L 160.0
#define l 250.0
//弧度转化为角度
#define RAD_TO_DEG (180.0/M_PI)
int inverse_kinematics(double x,double y,double *Ltheta,double *Rtheta)
{
    //计算P点到原点的值
    double Lr=sqrt(x*x+y*y);
    //计算左臂是否可以到达
    if (Lr<fabs(L-l) || Lr>L+l)
        return -1;
    //计算左臂的方位角β
    double beta=atan2(y,x);
    double cos_alpha=(L * L + Lr * Lr - l*l)/(2.0 *L *Lr);
    //防止浮点误差导致cos_alpha大于1
    if (cos_alpha > 1.0) cos_alpha = 1.0;
    if (cos_alpha < -1.0) cos_alpha = -1.0;
    double alpha = acos(cos_alpha);
    * Ltheta = alpha + beta;

    //计算P点相对于右电机(D，0）的坐标偏移
    double dx = x-D;
    double dy = y;
    //计算P到右电机的值
    double Rr=sqrt(dx * dx + dy * dy);
    //计算右臂是否可以到达
    if (Rr<fabs(L-l) || Rr>L+l)
        return -1;
    //计算右臂的方位角γ
    double gamma = atan2(dy,dx);
    //计算角PO2B的夹角alphaR
    double cos_alphaR=(L * L + Rr * Rr - l * l)/(2.0 * L * Rr);
    if (cos_alphaR > 1.0) cos_alphaR = 1.0;
    if (cos_alphaR < -1.0) cos_alphaR = -1.0;
    double alphaR=acos(cos_alphaR);
    * Rtheta = alphaR + gamma;
    return 0;
}
void go_to_position(double x,double y)
{
    double Ltheta,Rtheta;
    if (inverse_kinematics(x,y,&Ltheta,&Rtheta)!=0)
        return;
    double theta1 = Ltheta *RAD_TO_DEG;
    double theta2 = Rtheta *RAD_TO_DEG;

    int16_t pluse1 = (int16_t)(theta1 * (660.0/360.0));
    int16_t pluse2 = (int16_t)(theta2 * (660.0/360.0));
    Outer1.Target=pluse1;
    Outer2.Target=pluse2;

}

