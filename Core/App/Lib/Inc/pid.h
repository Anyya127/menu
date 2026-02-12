#ifndef __PID_H
#define __PID_H

#include <stdint.h>
#include <sys/types.h>
#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "math.h"
#include "usart.h"
#include <stdio.h>

/* PID运行状态 */
typedef enum {
  PID_STATUS_READY = 0,
  PID_STATUS_RUNNING,
  PID_ERROR,
  PID_ERROR_SATURATION_MAX,
  PID_ERROR_SATURATION_MIN,
} PID_Status;

/* PID控制器结构体 */
typedef struct {
  // 用户设定参数
  float Kp;          // 比例系数
  float Ki;          // 积分系数
  float Kd;          // 微分系数
  float Target;      // 目标值 (设定值)
  float OutputMax;   // 输出上限
  float OutputMin;   // 输出下限
  float IntegralMax; // 积分限幅上限 (抗饱和)
  float IntegralMin; // 积分限幅下限

  // 运行时状态变量
  float Actual;              // 实际输出值
  float LastActual;          // 上一次实际输出值(微分先行需要)
  float PrevActual;          // 上上次实际输出值(增量式微分先行需要)
                             //
  float CurrentProportional; // 当前比例项输出
  float Integral;            // 积分项累计
  float CurrentIntegral;     // 积分当前项输出
  float IntegralOutput_last; // 上次积分项输出
  float CurrentError;        // 当前误差
  float LastError;           // 上一次误差
  float PrevError;           // 上上次误差 (增量式需要)
  float LastOutput;          // 上一次输出
  float CurrentDerivativet;  // 当前微分项输出(不完全微分需要)
  float LastDerivativet;     // 上一次微分项输出(不完全微分需要)
  float PrevDerivativet;     // 上上次微分项输出(增量式不完全微分需要)

  // 状态与调试
  PID_Status Status;

  int UpdateCount;

} PID_Controller;

/* PID控制器模式选择 (0失能，1使能)*/
typedef struct {
  // 运行模式
  uint8_t
      PositionMode; // 位置式PID使能(位置式与增量式二选一)___________(默认位置式)
  uint8_t IncrementalMode; // 增量式PID使能(位置式与增量式二选一)
  // 积分控制
  uint8_t integral_limiting;              // 积分限幅使能___________(默认使能)
  uint8_t integral_separation;            // 积分分离使能___________(默认失能)
  uint16_t integral_separation_threshold; // 积分分离阈值
  uint8_t integration_variablespeed;      // 积分变速度使能___________(默认失能)
  uint8_t IntegralOutput_filter; // 积分输出滤波使能___________(默认失能)
  // 微分控制
  uint8_t differential_drecedence;    // 微分先行使能___________(默认失能)
  uint8_t differentiation_incomplete; // 不完微分全使能___________(默认失能)
  // 输出控制
  uint8_t output_offset;  // 输出偏移使能(默认失能)
  uint16_t offset_value;  // 偏移量
  uint8_t Input_deadzone; // 输入死区使能___________(默认失能)
  float deadzone_value;   // 死区阈值___________(默认失能)
} PID_Mode;

/* ========== 用户函数接口 ========== */

// 函数：初始化PID控制器
// 参数：*pid - PID控制器结构体指针
//       Kp, Ki, Kd - PID参数
//       OutputMax, OutputMin - 输出限幅
void PID_Init(PID_Controller *pid, PID_Mode *mode, float Kp, float Ki, float Kd,
              float OutputMax, float OutputMin);

// 函数：执行PID计算
// 参数：*pid - PID控制器结构体指针
//       Current - 当前反馈值
// 返回：PID控制器的输出
float PID_Calculate(PID_Controller *pid, PID_Mode *mode, float Current);

// 函数：重置PID控制器状态(指将各运行时状态变量变量清零)
// 参数：*pid - PID控制器结构体指针
void PID_Reset(PID_Controller *pid);

// 函数：设置PID参数 (运行时动态调整)
// 参数：*pid - PID控制器结构体指针
//       Kp, Ki, Kd - 新的PID参数
void PID_SetParameters(PID_Controller *pid, float Kp, float Ki, float Kd);

// 函数：设置目标值
// 参数：*pid - PID控制器结构体指针
//       Target - 新的目标值
void PID_SetTarget(PID_Controller *pid, float Target);

// 函数：获取当前PID状态
// 参数：*pid - PID控制器结构体指针
// 返回：PID状态 (PID_Status枚举)
PID_Status PID_GetStatus(PID_Controller *pid);

// 函数：调试打印PID信息 )
// 参数：*pid - PID控制器结构体指针
void PID_DebugPrint(PID_Controller *pid, UART_HandleTypeDef *huart);

#ifdef __cplusplus
}
#endif

#endif /* __PID_LIBRARY_H */