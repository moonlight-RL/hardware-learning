# STM32_Week2_Review

STM32F103 第 2 周学习复盘：从**裸寄存器**到 **HAL 库**，再到**状态机**，三个递进的小工程 + 一份理论笔记。

## 目录

| 工程 | 内容 | 技术点 |
| --- | --- | --- |
| [01_register_led](01_register_led/) | 纯寄存器点亮 PC13 | 时钟使能、CRH 配置、ODR 翻转 |
| [02_button_led](02_button_led/) | 按键控制 LED | 上拉输入、`HAL_GPIO_ReadPin`、软件消抖 |
| [03_state_machine_led](03_state_machine_led/) | 状态机三色彩灯 | 状态变量、逻辑解耦、6 种颜色循环 |
| [notes/week2.md](notes/week2.md) | 理论复盘笔记 | 三道检查题参考答案 |

## 硬件平台

- 开发板：STM32F103（最小系统板 / Blue Pill）
- 板载 LED：PC13（低电平点亮）
- 按键：PA0（内部上拉，按下为低）
- 三色 LED：PA0 / PA1 / PA2 各串 1kΩ 限流电阻

## 学习路径

1. **第 1 步：纯寄存器** —— 不依赖任何库，直接对 `RCC`、`GPIO` 寄存器写值。理解"开时钟 → 配模式 → 写数据"这一固定套路。
2. **第 2 步：HAL 库** —— 用 `HAL_GPIO_ReadPin` / `HAL_GPIO_WritePin` 完成同样的读写，把底层细节交给库，同时处理按键抖动。
3. **第 3 步：状态机** —— 用状态变量把"每个灯什么时候亮"的复杂逻辑拆开，避免一堆互相纠缠的 `if-else`。

## 备注

`02`、`03` 两个工程的 `main.c` 只保留核心逻辑，实际编译需要 CubeMX 生成的 `main.h`、`SystemClock_Config()`、`MX_GPIO_Init()` 等配套文件。
