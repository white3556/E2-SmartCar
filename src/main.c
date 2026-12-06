/**
 * @file    main.c
 * @brief   智能小车主循环：传感器采样 -> 偏差解算 -> PID -> 差速输出
 * @note    对应报告第 3 章「软件设计与关键代码」。
 *          本文件为示例骨架，请替换成你自己的工程源码。
 */
#include <stdint.h>
#include "pid.h"

/* 硬件抽象层提供的接口（在 BSP 中实现） */
extern uint16_t adc_read_track(uint8_t ch);
extern void     motor_set_speed(int16_t left, int16_t right);
extern void     delay_ms(uint32_t ms);

#define TRACK_CH_NUM     5      /* 五路红外循迹传感器 */
#define BASE_SPEED       60     /* 基础占空比 (%) */
#define SAMPLE_PERIOD    10     /* 采样周期 (ms) */
#define ADC_THRESHOLD    2000   /* 黑白线阈值，需实测标定 */
#define DUTY_MAX         100

/* 各传感器横向位置权重：负号表示偏左，正号表示偏右 */
static const int8_t sensor_weight[TRACK_CH_NUM] = { -2, -1, 0, 1, 2 };
static PID_t pid;

static int16_t clamp_duty(int16_t v)
{
    if (v > DUTY_MAX)  return DUTY_MAX;
    if (v < -DUTY_MAX) return -DUTY_MAX;
    return v;
}

/**
 * 计算横向偏差：对触发黑线的传感器位置做加权平均
 * 返回值约在 -2 ~ +2 之间；偏差为负表示赛道偏左
 */
static float calc_track_error(void)
{
    int32_t weighted_sum = 0;
    int32_t active_count = 0;

    for (uint8_t i = 0; i < TRACK_CH_NUM; ++i) {
        if (adc_read_track(i) > ADC_THRESHOLD) {
            weighted_sum += sensor_weight[i];
            active_count++;
        }
    }

    /* 全部脱离赛道时保持上一时刻方向，避免急转 */
    if (active_count == 0) {
        return 0.0f;
    }
    return (float)weighted_sum / (float)active_count;
}

int main(void)
{
    pid_init(&pid, 1.2f, 0.05f, 0.8f, (float)SAMPLE_PERIOD / 1000.0f);

    while (1) {
        /* 1. 采样与偏差解算 */
        float error = calc_track_error();

        /* 2. 以偏差 0 为设定值做 PID，输出差速修正量 */
        float correction = pid_update(&pid, 0.0f, error);

        /* 3. 差速：一侧加速、另一侧减速实现转向 */
        int16_t left  = (int16_t)(BASE_SPEED + correction);
        int16_t right = (int16_t)(BASE_SPEED - correction);

        motor_set_speed(clamp_duty(left), clamp_duty(right));
        delay_ms(SAMPLE_PERIOD);
    }
}
