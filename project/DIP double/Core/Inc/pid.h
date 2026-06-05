//
// Created by NH on 2026/4/20.
//

#ifndef DIP_PID_H
#define DIP_PID_H
typedef struct PID
{
    float Actual1;
    float Target;
    float Actual;
    float Out;

    float Kp;
    float Ki;
    float Kd;

    float Error0;
    float Error1;
    float ErrorInt;

    float OutMax;
    float OutMin;
}PID;
void PID_Update(PID *p);
#endif //DIP_PID_H