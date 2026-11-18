#include "main.h"

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init(); // CubeMX自动生成的初始化(PA0/PA1/PA2推挽输出)

  int state = 0; // 定义状态变量

  while (1)
  {
      // 红灯逻辑 (PA0)
      if (state <= 2 || state == 5) {
          HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET);
      } else {
          HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);
      }

      // 绿灯逻辑 (PA1)
      if (state >= 1 && state <= 3) {
          HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
      } else {
          HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);
      }

      // 蓝灯逻辑 (PA2)
      if (state >= 2) {
          HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET);
      } else {
          HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET);
      }

      HAL_Delay(300); // 状态切换间隔
      state++;
      if (state > 5) state = 0;
  }
}
