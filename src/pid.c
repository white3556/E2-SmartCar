/**
 * @file    pid.c
 * @brief   位置式 PID 控制器实现（含积分限幅与输出限幅）
 * @note    报告第 3 章通过 \inputminted 直接引入本文件，
 *          修改这里的代码后重新编译 PDF 即自动同步。
 */
#include "pid.h"

#define INTEGRAL_LIMIT   50.0f   /* 积分项限幅，防止积分饱和 */
#define OUTPUT_LIMIT     100.0f  /* 占空比修正量上限 (%) */

static float clampf(float v, float lo, float hi)
{
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

void pid_init(PID_t *pid, float kp, float ki, float kd, float dt)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->dt = (dt > 0.0f) ? dt : 0.01f;
    pid->out_min = -OUTPUT_LIMIT;
    pid->out_max =  OUTPUT_LIMIT;
    pid_reset(pid);
}

void pid_reset(PID_t *pid)
{
    pid->integral   = 0.0f;
    pid->prev_error = 0.0f;
}

float pid_update(PID_t *pid, float setpoint, float measured)
{
    float error = setpoint - measured;

    /* 积分累加并限幅 */
    pid->integral = clampf(pid->integral + error * pid->dt,
                           -INTEGRAL_LIMIT, INTEGRAL_LIMIT);

    float derivative = (error - pid->prev_error) / pid->dt;
    pid->prev_error = error;

    float output = pid->kp * error
                 + pid->ki * pid->integral
                 + pid->kd * derivative;

    return clampf(output, pid->out_min, pid->out_max);
}
