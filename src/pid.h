/**
 * @file    pid.h
 * @brief   位置式 PID 控制器接口
 */
#ifndef PID_H
#define PID_H

#include <stdint.h>

typedef struct {
    float kp;            /* 比例系数 */
    float ki;            /* 积分系数 */
    float kd;            /* 微分系数 */
    float dt;            /* 采样周期 (s) */
    float integral;      /* 积分累加项 */
    float prev_error;    /* 上一时刻偏差 */
    float out_min;       /* 输出下限 */
    float out_max;       /* 输出上限 */
} PID_t;

void  pid_init(PID_t *pid, float kp, float ki, float kd, float dt);
float pid_update(PID_t *pid, float setpoint, float measured);
void  pid_reset(PID_t *pid);

#endif /* PID_H */
