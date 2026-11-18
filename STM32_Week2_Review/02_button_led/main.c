#include "main.h"

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init(); // CubeMX自动生成的初始化(PA0上拉输入, PC13推挽输出)

  while (1)
  {
      // 读取 PA0 引脚（按键）
      if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET)
      {
          // 如果按键按下（低电平），点亮 PC13 LED（低电平亮）
          HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
      }
      else
      {
          // 如果按键松开（高电平），熄灭 PC13 LED（高电平灭）
          HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
      }
      HAL_Delay(20); // 简单消抖
  }
}
