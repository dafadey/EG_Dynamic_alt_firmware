#pragma once

#include <stdint.h>
  
/* memory and peripheral start addresses */
#define FLASH_BASE      0x08000000
#define SRAM_BASE       0x20000000
#define PERIPH_BASE     0x40000000
 
/* work out end of RAM address as initial stack pointer */
#define SRAM_SIZE       10*1024     // STM32F103C6T6A has 10 Kbyte of RAM
#define SRAM_END        (SRAM_BASE + SRAM_SIZE)
 
#define OUTPUT_MODE     (0x02) // output mode: gp push-pull + 2MHz
#define FASTOUTPUT_MODE     (0x03) // output mode: gp push-pull + 50MHz
#define APPOUT_MODE     (0x0b) // output mode: b = [CNF]10 MODE[11]  50MHz + Alternate Push-pull
#define APPOUT_MODE10   (0x09) // output mode: 9 = [CNF]10 MODE[01]  10MHz + Alternate Push-pull
#define FINPUT_MODE     (0x04) // output mode: 4 = [CNF]01 MODE[00]  Input mode + floating input
#define PINPUT_MODE     (0x08) // output mode: 8 = [CNF]10 MODE[00]  Input mode + pull up / pull down mode
 
#define FLASH_ACR       (*(volatile unsigned long*)(PERIPH_BASE + 0x22000))

/* RCC peripheral addresses applicable to GPIOA */
#define RCC_BASE        (PERIPH_BASE + 0x21000)
#define RCC_BDCR        (*(volatile unsigned long*)(RCC_BASE + 0x20))
#define RCC_APB2ENR     (*(volatile unsigned long*)(RCC_BASE + 0x18))
#define RCC_APB1ENR     (*(volatile unsigned long*)(RCC_BASE + 0x1C))
#define RCC_APB1RSTR    (*(volatile unsigned long*)(RCC_BASE + 0x10))
#define RCC_CFGR        (*(volatile unsigned long*)(RCC_BASE + 0x04))
#define RCC_CR          (*(volatile unsigned long*)(RCC_BASE + 0x00))

#define EXTI_BASE       (PERIPH_BASE + 0x10400)
#define EXTI_IMR        (*(volatile unsigned long*)(EXTI_BASE))
#define EXTI_RTSR       (*(volatile unsigned long*)(EXTI_BASE + 0x08))
#define EXTI_SWIER      (*(volatile unsigned long*)(EXTI_BASE + 0x10))
#define EXTI_PR         (*(volatile unsigned long*)(EXTI_BASE + 0x14))

#define AFIO_EXTICR1    (*(volatile unsigned long*)(PERIPH_BASE + 0x10008))

//CORTEX-M3 NTERNAL Peripherials
#define NVIC_BASE       0xE000E100
#define NVIC_ISER0      (*(volatile unsigned long*)(NVIC_BASE))
#define NVIC_ISER1      (*(volatile unsigned long*)(NVIC_BASE + 0x04))
#define NVIC_ICPR0      (*(volatile unsigned long*)(NVIC_BASE + 0x180))
#define NVIC_ICPR1      (*(volatile unsigned long*)(NVIC_BASE + 0x184))
#define NVIC_STIR       (*(volatile unsigned long*)(NVIC_BASE + 0xE00))

#define SCB_BASE        0xE000ED00
#define SCB_VTOR        (*(volatile unsigned long*)(SCB_BASE+0x08))

//TIM:
typedef struct {
  uint32_t CR1; //(BASE)) //p338
  uint32_t CR2; //(BASE+0x04)) //p339
  uint32_t SMCR; //(BASE+0x08)) //p342
  uint32_t DIER; //(BASE+0x0C)) //p344
  uint32_t SR; //(BASE+0x10)) //p346
  uint32_t EGR; //(BASE+0x14)) //p348
  uint32_t CCMR1; //(BASE+0x18)) //p349
  uint32_t CCMR2; //(BASE+0x1C)) //p351
  uint32_t CCER; //(BASE+0x20)) //p353
  uint32_t CNT; //(BASE+0x24)) //p356 counter value 16bit
  uint32_t PSC; //(BASE+0x28)) //p356 prescaler (x+1) 16bit
  uint32_t ARR; //(BASE+0x2C)) //p356 auto reload value 16bit
  uint32_t RCR; //(BASE+0x30)) //p357 repetition counter 8bit
  uint32_t CCR1; //(BASE+0x34)) //p357
  uint32_t CCR2; //(BASE+0x38)) //p358
  uint32_t CCR3; //(BASE+0x3C)) //p358
  uint32_t CCR4; //(BASE+0x40)) //p359
  uint32_t BDTR; //(BASE+0x44)) //p359
  uint32_t DCR; //(BASE+0x48)) //p361
  uint32_t DMAR; //(BASE+0x4C)) //p362 DMA address for full transfer
} TIM;

#define TIM2_BASE       0x40000000 // TIM2
#define TIM2            ((volatile TIM*) TIM2_BASE)

#define TIM3_BASE       0x40000400 // TIM3
#define TIM3            ((volatile TIM*) TIM3_BASE)

#define TIM4_BASE       0x40000800 // TIM4
#define TIM4            ((volatile TIM*) TIM4_BASE)

#define TIM5_BASE       0x40000C00 // TIM5
#define TIM5            ((volatile TIM*) TIM5_BASE)

//RTC:

typedef struct {
  uint32_t CRH; //(BASE+0x00)) // various interrupt enable bits. =0 for no interrupts at all
  uint32_t CRL; //(BASE+0x04)) // mostly status stuff (normally not needed)
  uint32_t PRLH; //(BASE+0x08)) // 3:0 = 19:16bits of prescaler
  uint32_t PRLL; //(BASE+0x0C)) // 15:0 = 15:0bits of prescaler
  uint32_t DIVH; //(BASE+0x10)) // 3:0 = 19:16bits of divisor read only USEFULL TO GET PRECISION VALUES OF CURRENT TIME
  uint32_t DIVL; //(BASE+0x14)) // 15:0 = 15:0bits of divisor read only USEFULL TO GET PRECISION VALUES OF CURRENT TIME
  uint32_t CNTH; //(BASE+0x18)) // 15:0 = 31:16 bits of counter
  uint32_t CNTL; //(BASE+0x1C)) // 15:0 = 15:0bits of counter
  uint32_t ALRH; //(BASE+0x20)) // 15:0 = 31:16 bits of alarm
  uint32_t ALRL; //(BASE+0x24)) // 15:0 = 15:0bits of alarm
} RTC_type;

#define RTC_BASE        0x40002800
#define RTC             ((volatile RTC_type*) RTC_BASE)

//PWR:

#define PWR_CR          (*(volatile unsigned long*) (0x40007000))

//ADC:
typedef struct {
  uint32_t SR; //(BASE+0x00)) // pp 237
  uint32_t CR1; //(BASE+0x04)) // pp 238
  uint32_t CR2; //(BASE+0x08)) // pp 240
  uint32_t SMPR1; //(BASE+0x0C)) // pp 244
  uint32_t SMPR2; //(BASE+0x10)) // pp 245
  uint32_t JOFR1; //(BASE+0x14)) // pp 245
  uint32_t JOFR2; //(BASE+0x18)) // pp 245
  uint32_t JOFR3; //(BASE+0x1C)) // pp 245
  uint32_t JOFR4; //(BASE+0x20)) // pp 245
  uint32_t HTR; //(BASE+0x24)) // pp 246
  uint32_t LTR; //(BASE+0x28)) // pp 246
  uint32_t SQR1; //(BASE+0x2C)) // pp 247
  uint32_t SQR2; //(BASE+0x30)) // pp 248
  uint32_t SQR3; //(BASE+0x34)) // pp 249
  uint32_t JSQR; //(BASE+0x38)) // pp 250
  uint32_t JDR1; //(BASE+0x3C)) // pp 251
  uint32_t JDR2; //(BASE+0x40)) // pp 251
  uint32_t JDR3; //(BASE+0x44)) // pp 251
  uint32_t JDR4; //(BASE+0x48)) // pp 251
  uint32_t DR; //(BASE+0x4C)) // pp 251
} ADC;

#define ADC1_BASE       0x40012400
#define ADC1            ((volatile ADC*) ADC1_BASE)

//USART:
//usefull bits
#define USART_RXNE      (1<<5UL)
#define USART_TC        (1<<6UL)
#define USART_TXE       (1<<7UL)
#define USART_NE        (1<<2UL)
#define USART_FE        (1<<1UL)
#define USART_PE        (1UL)
//registers
typedef struct
{
  uint32_t SR;    // (r) CTS: CTS flag | (r) LBD: LIN break det flag | (r) TXE: Transmit data reg empty | (r) TC: Transmission complete | (r) RXNE: Read data register not empty | (r) IDLE: IDLE line det | (r) ORE: Overrun err | (r) NE: Noise err flag | (r) FE: Framing err | (r) PE: Parity err
  uint32_t DR;
  uint32_t BRR;
  uint32_t CR1;
  uint32_t CR2;
  uint32_t CR3;
  uint32_t GTPR;
} USART;

//USART1
#define USART1_BASE     (PERIPH_BASE + 0x13800)
#define USART1          ((volatile USART*) USART1_BASE)

//led is connected to 12 pin of port C. lets set some convenience addresses to get there, configure and blink! 
#define LED_PIN_MY      12
#define LED_PIN_STM     13
#define MCO_PIN         8
#define GPIOC_BASE      (PERIPH_BASE + 0x11000)
#define GPIOA_BASE      (PERIPH_BASE + 0x10800)

#define ENTER_CRITICAL asm volatile("cpsid i"); //disable all interrupts
#define LEAVE_CRITICAL asm volatile("cpsie i"); //enable all interrupts

typedef struct 
{
  uint32_t CRL;
  uint32_t CRH;
  uint32_t IDR;
  uint32_t ODR;
  uint32_t BSRR;
  uint32_t BRR;
  uint32_t LCKR;
} GPIO;

#define GPIOC           ((volatile GPIO*) GPIOC_BASE)
#define GPIOA           ((volatile GPIO*) GPIOA_BASE)

#define ENTER_CRITICAL asm volatile("cpsid i"); //disable all interrupts
#define LEAVE_CRITICAL asm volatile("cpsie i"); //enable all interrupts

void stub() {}
void haltstub() {while(1);}
