#include <stdint.h>

// 定义寄存器地址
#define RCC_APB2ENR   *(volatile uint32_t *)0x40021018
#define GPIOC_CRH     *(volatile uint32_t *)0x40011004
#define GPIOC_ODR     *(volatile uint32_t *)0x4001100C

void delay(volatile uint32_t count) {
    while(count--);
}

int main(void)
{
    // 1. 开启 GPIOC 的时钟 (第4位)
    RCC_APB2ENR |= (1 << 4);

    // 2. 配置 PC13 引脚为推挽输出 (0010)
    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |=  (0x2 << 20);

    while(1)
    {
        // 3. 翻转 PC13 的电平
        GPIOC_ODR ^= (1 << 13);
        delay(1000000);
    }
}
