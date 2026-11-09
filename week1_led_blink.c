#include <stdint.h>

// 定义寄存器
#define RCC_APB2ENR   *(volatile uint32_t *)0x40021018
#define GPIOC_CRH     *(volatile uint32_t *)0x40011004
#define GPIOC_ODR     *(volatile uint32_t *)0x4001100C
#define GPIOB_CRH     *(volatile uint32_t *)0x40010C04 // PB寄存器
#define GPIOB_ODR     *(volatile uint32_t *)0x40010C0C
#define GPIOA_CRL     *(volatile uint32_t *)0x40010800 // PA寄存器
#define GPIOA_ODR     *(volatile uint32_t *)0x4001080C

void delay(volatile uint32_t count) { while(count--); }

int main(void)
{
    // 开启 A, B, C 三个端口的时钟
    RCC_APB2ENR |= (1 << 2) | (1 << 3) | (1 << 4);

    // 配置 PC13 为推挽输出
    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |=  (0x2 << 20);

    // 配置 PB12 为推挽输出
    GPIOB_CRH &= ~(0xF << 16);
    GPIOB_CRH |=  (0x2 << 16);

    // 配置 PA5 为推挽输出
    GPIOA_CRL &= ~(0xF << 20);
    GPIOA_CRL |=  (0x2 << 20);

    for(;;)
    {
        // 三个引脚同时翻转（异或）
        GPIOC_ODR ^= (1 << 13);
        GPIOB_ODR ^= (1 << 12);
        GPIOA_ODR ^= (1 << 5);

        // 加大延时，绝对能肉眼看清
        delay(5000000);
    }
}
