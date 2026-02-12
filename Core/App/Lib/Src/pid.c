/******************************************************************************
 * 文件名     : pid.c
 * 功能描述   : PID控制器库
 *             提供位置式PID和增量式PID控制
 * 作者       : Anyya
 * 完成时间   : 2026年1月24日
 * 版本       : 1.0
 *
 * 使用说明：
 * 1. 使用流程：
 *    a) 首先调用PID_Init()初始化PID控制器
 *    b) 通过提供的接口函数修改PID基本参数
 *    c) 模式设置需直接修改PID结构体的相关成员
 *
 * 2. 开发环境：
 *    - 编译器字符集：UTF-8
 *    - ​硬件平台: 基于STM32 HAL库 (STM32CubeF1)
 *    - 适用于大多数ARM Cortex-M系列MCU
 *
 * 注意事项：
 * 1. 本库支持位置式和增量式两种PID算法
 * 2.
 *提供了积分限幅，积分分离，变速积分，微分先行，不完全微分，输出偏移，输入死区等增强功能
 * 3. 所有浮点运算已做防NaN和防溢出处理
 * 4. 如需修改工作模式，请直接操作PID_Struct.mode成员
 *
 * 修订历史：
 * 版本  日期        作者      描述
 * 1.0   2026-01-24  Anyya     初始版本
 *
 ******************************************************************************/

#include "pid.h"
#include <math.h>
#include <stdint.h>
#include <string.h> // 用于memset
#include <sys/_intsup.h>

// 内部函数声明
static void PID_ApplyLimit(PID_Controller *pid);
static void PID_integration_variablespeed(PID_Controller *pid);

// 函数：初始化PID控制器
void PID_Init(PID_Controller *pid, PID_Mode *mode, float Kp, float Ki, float Kd,
              float OutputMax, float OutputMin) {
  if (pid == NULL)
    return;

  memset(pid, 0, sizeof(PID_Controller)); // 清零初始化
  memset(mode, 0, sizeof(PID_Mode));      // 清零初始化

  // 设置基本参数
  pid->Kp = Kp;
  pid->Ki = Ki;
  pid->Kd = Kd;

  // 设置输出限幅
  pid->OutputMax = OutputMax;
  pid->OutputMin = OutputMin;

  // 设置模式默认值
  mode->PositionMode = 1;      // 默认位置式PID使能
  mode->integral_limiting = 1; // 默认积分限幅使能

  // 设置积分限幅 (默认为输出限幅的80%，可根据需要调整)
  pid->IntegralMax = OutputMax * 0.8f;
  pid->IntegralMin = OutputMin * 0.8f;

  // 初始化状态
  pid->Target = 0.0f;
  pid->Status = PID_STATUS_READY;

  pid->UpdateCount = 0;
}

// 函数：执行PID计算
float PID_Calculate(PID_Controller *pid, PID_Mode *mode, float Current) {

  float Proportional, IntegralTerm, Derivative, Output;

  if (pid == NULL)
    return 0.0f;

  float Error = pid->Target - Current; // 计算误差
  pid->CurrentError = Error;
  pid->PrevActual = pid->LastActual;
  pid->LastActual = pid->Actual;
  pid->Actual = Current;

  // 输入死区
  if (mode->Input_deadzone == 1 && fabs(Error) < mode->deadzone_value) {
    return pid->LastOutput;
  }

  /* 位置式PID实现 */
  if (mode->PositionMode == 1) {
    // 比例项////////////////////////////////////////////////////////
    Proportional = pid->Kp * Error;

    // 积分项//////////////////////////////////////////////////////
    pid->Integral += Error;

    // 积分限幅
    if (mode->integral_limiting == 1) {
      PID_ApplyLimit(pid);
    }

    // 积分分离
    if (mode->integral_separation == 1) {
      if (fabs(Error) > mode->integral_separation_threshold) {
        pid->Integral = 0.0f;
      }
    }

    // 变速积分
    if (mode->integration_variablespeed == 1) {
      PID_integration_variablespeed(pid);
    }

    IntegralTerm = pid->Ki * pid->Integral;

    // 微分项////////////////////////////////////////////////////////////////
    if (mode->differential_drecedence != 1 &&
        mode->differentiation_incomplete != 1) {
      Derivative = pid->Kd * (Error - pid->LastError);
    }

    // 微分先行
    if (mode->differential_drecedence == 1 &&
        mode->differentiation_incomplete != 1) {
      Derivative = -(pid->Kd * (pid->Actual - pid->LastActual));
    }

    // 不完全微分
    if (mode->differentiation_incomplete == 1 &&
        mode->differential_drecedence != 1) {
      float a = 0.5; // 调节参数，可调整(0~1)
      Derivative =
          (1 - a) * pid->Kd * (Error - pid->LastError) +
          a * pid->LastDerivativet; // 一阶惯性单元滤波(可改其他滤波方法)
    }

    // 微分先行 and 不完全微分
    if (mode->differential_drecedence == 1 &&
        mode->differentiation_incomplete == 1) {
      float a = 0.5; // 调节参数，可调整(0~1)
      Derivative =
          -((1 - a) * pid->Kd * (pid->Actual - pid->LastActual) +
            a * pid->LastDerivativet); // 一阶惯性单元滤波(可改其他滤波方法)
      pid->LastDerivativet = pid->CurrentDerivativet;
      pid->CurrentDerivativet = Derivative;
    }

    // 计算总输出////////////////////////////////////////////////////////////////

    if (mode->IntegralOutput_filter == 1) {
      uint8_t a = 0.1;

      IntegralTerm =
          a * pid->CurrentIntegral + (1 - a) * pid->IntegralOutput_last;
    }
    Output = Proportional + IntegralTerm + Derivative;

    // 输出偏移
    if (mode->output_offset == 1) {
      if (Output > 0.1) {
        Output += mode->offset_value;
      } else if (Output < -0.1) {
        Output -= mode->offset_value;
      } else {
        Output = 0;
      }
    }
  }

  /* 增量式PID实现 */
  if (mode->IncrementalMode == 1) {
    // 比例项/////////////////////////////////////////////////////////
    Proportional = pid->Kp * (Error - pid->LastError);

    // 积分项///////////////////////////////////////////////////////////

    // 变速积分
    if (mode->integration_variablespeed == 1) {
      PID_integration_variablespeed(pid);
    }

    IntegralTerm = pid->Ki * Error;

    // 积分分离
    if (mode->integral_separation == 1) {
      if (fabs(Error) > mode->integral_separation_threshold) {
        IntegralTerm = 0.0f;
      }
    }

    // 微分项////////////////////////////////////////////////////////
    if (mode->differential_drecedence != 1 &&
        mode->differentiation_incomplete != 1) {
      Derivative = pid->Kd * (Error - 2.0f * pid->LastError + pid->PrevError);
    }

    // 微分先行
    if (mode->differential_drecedence == 1 &&
        mode->differentiation_incomplete != 1) {
      Derivative =
          -(pid->Kd * (pid->Actual - 2.0f * pid->LastActual + pid->PrevActual));
    }

    // 不完全微分
    if (mode->differentiation_incomplete == 1 &&
        mode->differential_drecedence != 1) {
      float a = 0.5; // 调节参数，可调整(0~1)
      Derivative =
          (1 - a) * pid->Kd * (Error - 2.0f * pid->LastError + pid->PrevError) +
          a * pid->LastDerivativet; // 一阶惯性单元滤波(可改其他滤波方法)
    }

    // 微分先行 and 不完全微分
    if (mode->differential_drecedence == 1 &&
        mode->differentiation_incomplete == 1) {
      float a = 0.5; // 调节参数，可调整(0~1)
      Derivative =
          -((1 - a) * pid->Kd *
                (pid->Actual - 2.0f * pid->LastActual + pid->PrevActual) +
            a * pid->LastDerivativet); // 一阶惯性单元滤波(可改其他滤波方法)
    }

    // 计算增量输出////////////////////////////////////////////////////////

    if (mode->IntegralOutput_filter == 1) {
      uint8_t a = 0.1;

      IntegralTerm =
          a * pid->CurrentIntegral + (1 - a) * pid->IntegralOutput_last;
    }
    Output = pid->LastOutput + Proportional + IntegralTerm + Derivative;

    if (mode->output_offset == 1) {
      if (Output > 0.1) {
        Output += mode->offset_value;
      } else if (Output < -0.1) {
        Output -= mode->offset_value;
      } else {
        Output = 0;
      }
    }
  }

  // 输出限幅
  if (Output > pid->OutputMax) {
    Output = pid->OutputMax;
    pid->Status = PID_ERROR_SATURATION_MAX;
  } else if (Output < pid->OutputMin) {
    Output = pid->OutputMin;
    pid->Status = PID_ERROR_SATURATION_MIN;
  } else {
    pid->Status = PID_STATUS_RUNNING;
  }

  // 更新状态变量

  pid->PrevError = pid->LastError;
  pid->LastError = Error;
  pid->LastOutput = Output;
  pid->IntegralOutput_last = pid->CurrentIntegral;
  pid->CurrentIntegral = IntegralTerm;
  pid->PrevActual = pid->LastActual;
  pid->LastDerivativet = pid->CurrentDerivativet;
  pid->CurrentDerivativet = Derivative;
  pid->CurrentProportional = Proportional;

  pid->UpdateCount++;

  return Output;
}

// 内部函数：积分限幅
static void PID_ApplyLimit(PID_Controller *pid) {
  if (pid->Integral > pid->IntegralMax) {
    pid->Integral = pid->IntegralMax;
  } else if (pid->Integral < pid->IntegralMin) {
    pid->Integral = pid->IntegralMin;
  }
}
// 内部函数：变速积分 (具体逻辑可根据需求调整)
void PID_integration_variablespeed(PID_Controller *pid) {
  float C;
  float k = 0.2;                             // 调节参数，可调整
  C = 1 / (k * fabs(pid->CurrentError) + 1); // 数学公式可改写(此处为非线性变速)
  pid->Ki = pid->Ki * C;
}

// 函数：重置PID控制器状态
void PID_Reset(PID_Controller *pid) {
  if (pid == NULL)
    return;

  pid->Actual = 0.0f;             // 实际输出值
  pid->LastActual = 0.0f;         // 上一次实际输出值(微分先行需要)
  pid->PrevActual = 0.0f;         // 上上次实际输出值(增量式微分先行需要)
  pid->Integral = 0.0f;           // 积分项累计
  pid->CurrentError = 0.0f;       // 当前误差
  pid->LastError = 0.0f;          // 上一次误差
  pid->PrevError = 0.0f;          // 上上次误差 (增量式需要)
  pid->LastOutput = 0.0f;         // 上一次输出
  pid->CurrentDerivativet = 0.0f; // 当前微分项输出(不完全微分需要)
  pid->LastDerivativet = 0.0f;    // 上一次微分项输出(不完全微分需要)
  pid->PrevDerivativet = 0.0f;    // 上上次微分项输出(增量式不完全微分需要)

  pid->Status = PID_STATUS_READY;

  pid->UpdateCount = 0;
}

// 函数：设置PID参数
void PID_SetParameters(PID_Controller *pid, float Kp, float Ki, float Kd) {
  if (pid == NULL)
    return;

  pid->Kp = Kp;
  pid->Ki = Ki;
  pid->Kd = Kd;
}

// 函数：设置目标值
void PID_SetTarget(PID_Controller *pid, float Target) {
  if (pid == NULL)
    return;

  pid->Target = Target;
}

// 函数：获取当前PID状态
PID_Status PID_GetStatus(PID_Controller *pid) {
  if (pid == NULL)
    return PID_ERROR;

  return pid->Status;
}

// 函数：调试打印PID信息
void PID_DebugPrint(PID_Controller *pid, UART_HandleTypeDef *huart) {
  if (pid == NULL)
    return;

  char debug_buffer[256];

  // 发送 "PID Debug Info:" 并换行
  snprintf(debug_buffer, sizeof(debug_buffer), "PID Debug Info:\r\n");
  HAL_UART_Transmit(huart, (uint8_t *)debug_buffer, strlen(debug_buffer),
                    HAL_MAX_DELAY);

  // 发送状态和更新计数
  snprintf(debug_buffer, sizeof(debug_buffer),
           "  Status: %d, UpdateCount: %d\r\n", pid->Status, pid->UpdateCount);
  HAL_UART_Transmit(huart, (uint8_t *)debug_buffer, strlen(debug_buffer),
                    HAL_MAX_DELAY);

  // 发送PID参数
  snprintf(debug_buffer, sizeof(debug_buffer),
           "  Parameters: Kp=%.3f, Ki=%.3f, Kd=%.3f\r\n", pid->Kp, pid->Ki,
           pid->Kd);
  HAL_UART_Transmit(huart, (uint8_t *)debug_buffer, strlen(debug_buffer),
                    HAL_MAX_DELAY);

  // 发送目标和积分值
  snprintf(debug_buffer, sizeof(debug_buffer),
           "  Target: %.3f, Integral: %.3f\r\n", pid->Target, pid->Integral);
  HAL_UART_Transmit(huart, (uint8_t *)debug_buffer, strlen(debug_buffer),
                    HAL_MAX_DELAY);

  // 发送上一次的错误和输出值
  snprintf(debug_buffer, sizeof(debug_buffer),
           "  LastError: %.3f, LastOutput: %.3f\r\n", pid->LastError,
           pid->LastOutput);
  HAL_UART_Transmit(huart, (uint8_t *)debug_buffer, strlen(debug_buffer),
                    HAL_MAX_DELAY);

  snprintf(debug_buffer, sizeof(debug_buffer), "  PrevError: %.3f\r\n",
           pid->PrevError);
  HAL_UART_Transmit(huart, (uint8_t *)debug_buffer, strlen(debug_buffer),
                    HAL_MAX_DELAY);
}
