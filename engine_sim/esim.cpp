#include "utils.h"
#include <stdio.h>

int main(void);
void TIM3_int(void);
void TIM2_int(void);

/* vector table */
unsigned long *vector_table[] __attribute__((section(".vector_table"))) =
{
    (unsigned long *) SRAM_END,    //   0x000 initial stack pointer
    (unsigned long *) main,        //   0x004 main as Reset
    (unsigned long *) haltstub,    //   0x008 halt as NMI
    (unsigned long *) haltstub,    //   0x00C halt as HardFailt
    (unsigned long *) haltstub,    //   0x010 halt as MemManage
    (unsigned long *) haltstub,    //   0x014 halt as BusFault
    (unsigned long *) haltstub,    //   0x018 halt as UsageFault
    (unsigned long *) stub,        //   0x01C RESERVED
    (unsigned long *) stub,        //   0x020 RESERVED
    (unsigned long *) stub,        //   0x024 RESERVED
    (unsigned long *) stub,        //   0x028 RESERVED
    (unsigned long *) haltstub,    //   0x02C halt as SVCall
    (unsigned long *) haltstub,    //   0x030 halt as Debug Monitor
    (unsigned long *) stub,        //   0x034 RESERVED
    (unsigned long *) haltstub,    //   0x038 halt as PendSV
    (unsigned long *) haltstub,    //   0x03C halt as SysTick
    (unsigned long *) stub,        // 0 0x040 halt as WWDG
    (unsigned long *) stub,        // 1 0x044 halt as PVD
    (unsigned long *) stub,        // 2 0x048 halt as Tamper
    (unsigned long *) stub,        // 3 0x04C halt as RTC
    (unsigned long *) stub,        // 4 0x050 halt as FLASH
    (unsigned long *) stub,        // 5 0x054 halt as RCC
    (unsigned long *) stub,      // 6 0x058 halt as EXTI0
    (unsigned long *) stub,        // 7 0x05C halt as EXTI1
    (unsigned long *) stub,        // 8 0x060 halt as EXTI2
    (unsigned long *) stub,        // 9 0x064 halt as EXTI3
    (unsigned long *) stub,        //10 0x068 halt as EXTI4
    (unsigned long *) stub,        //11 0x06C halt as DMA1_cha1
    (unsigned long *) stub,        //12 0x070 halt as DMA1_cha2
    (unsigned long *) stub,        //13 0x074 halt as DMA1_cha3
    (unsigned long *) stub,        //14 0x078 halt as DMA1_cha4
    (unsigned long *) stub,        //15 0x07C halt as DMA1_cha5
    (unsigned long *) stub,        //16 0x080 halt as DMA1_cha6
    (unsigned long *) stub,        //17 0x084 halt as DMA1_cha7
    (unsigned long *) stub,     //18 0x088 halt as ADC1 ADC2
    (unsigned long *) stub,        //19 0x08C halt as CAN1 TX
    (unsigned long *) stub,        //20 0x090 halt as CAN1 RX0
    (unsigned long *) stub,        //21 0x094 halt as CAN1 RX1
    (unsigned long *) stub,        //22 0x098 halt as CAN1 SCE
    (unsigned long *) stub,        //23 0x09C halt as EXTI9-5
    (unsigned long *) stub,        //24 0x0A0 halt as TIM1 Br
    (unsigned long *) stub,        //25 0x0A4 halt as TIM1 Upd
    (unsigned long *) stub,        //26 0x0A8 halt as TIM1 Trig
    (unsigned long *) stub,        //27 0x0AC halt as TIM1 CapCompare
    (unsigned long *) TIM2_int,    //28 0x0B0 halt as TIM2
    (unsigned long *) TIM3_int,    //29 0x0B4 halt as TIM3
    (unsigned long *) stub,        //30 0x0B8 halt as TIM4
    (unsigned long *) stub,        //31 0x0BC halt as I2C1_EV
    (unsigned long *) stub,        //32 0x0C0 halt as I2C1_ER
    (unsigned long *) stub,        //33 0x0C4 halt as I2C2_EV
    (unsigned long *) stub,        //34 0x0C8 halt as I2C2_ER
    (unsigned long *) stub,        //35 0x0CC halt as SPI1
    (unsigned long *) stub,        //36 0x0D0 halt as SPI2
    (unsigned long *) stub,  //37 0x0D4 halt as USART1
};

#define PLLON           (1 << 24)
#define PLLRDY          (1 << 25)
#define MCO             (0x4 << 24) //MCO = SYSCLCK
#define MCOHSI          (0x5 << 24) //MCO = HSI
#define MCOHSE          (0x6 << 24) //MCO = HSE
#define PLLX16          (0b1110 << 18) // x16 PLL for HSI
#define PLLX8           (0b0110 << 18) // x8 PLL for HSE
#define PLLX4           (0b0010 << 18) // x4
#define USBPRE          (1 << 22) // PLL is not devided
#define PPRE1           (0b111 << 8) // /16 APB1 slow prescaler (max36Mhz)
#define PPRE2           (0b000 << 11) // /1 APB2 fast prescaler (max 72Mhz used in USART1)
#define HPRE            (0b000 << 4) // /1 AHB prescaler
#define ADCPRE          (0b11 << 14) // /8
#define PLLSRCHSE       (1 << 16UL) // HSE as PLL input

#define USE_HSE

unsigned int alpha; // crank shaft position
unsigned int w; // crank shaft angular velocity
int a; // crank shaft acceleration
unsigned int injector1_duration; // in angle metric
unsigned int injector2_duration; // in angle metric
unsigned int tooth_change_count;

#define PIN_3     3
#define PIN_4     4
#define PIN_INJ1     7
#define PIN_INJ0     6
#define PIN_CS_SENSOR     5

unsigned int t2_loc;
int cur_event_id;

struct event {
  uint32_t bsr; // much more convenient to use to set/reset bits
  uint16_t time;
};

#define EVENTS_STACK_SIZE 8 // have to be power of two
event ev_stack[EVENTS_STACK_SIZE];
unsigned int ev_stack_bottom;
unsigned int ev_stack_top;

unsigned int next_stack_id(unsigned int id) {
  return (id + 1) & (EVENTS_STACK_SIZE - 1);
}

unsigned int prev_stack_id(unsigned int id) {
  return (id + EVENTS_STACK_SIZE - 1) & (EVENTS_STACK_SIZE - 1);
}

// event time, event type
unsigned int count2;
void TIM2_int(void) { // fast timer for simple events
  TIM2->SR = 0;

  unsigned int ev_stack_bottom_prev = ev_stack_bottom;
  GPIOA->BSRR = ev_stack[ev_stack_bottom].bsr;
  ev_stack_bottom = next_stack_id(ev_stack_bottom);

  if(ev_stack_bottom == ev_stack_top) { //stop the timer
    TIM2->CR1 &= ~(uint16_t) 1;
    return;
  }

  TIM2->EGR = (uint16_t) 1;
  unsigned int t = ev_stack[ev_stack_bottom].time - ev_stack[ev_stack_bottom_prev].time;
  TIM2->ARR = t == 0 ? 1 : t;

}

unsigned int count;
unsigned int count3;

void insert_event(event* ev) {
  ev_stack[ev_stack_top] = *ev;
  //sort

  int cur_id = ev_stack_top;
  int prev_id = prev_stack_id(cur_id);
  
  while(cur_id != ev_stack_bottom && ev_stack[cur_id].time < ev_stack[prev_id].time) {
    //swap
    event tmp = ev_stack[cur_id];
    ev_stack[cur_id] = ev_stack[prev_id];
    ev_stack[prev_id] = tmp;
    //go down
    cur_id = prev_id;
    prev_id = prev_stack_id(cur_id);
  }
  
  ev_stack_top = next_stack_id(ev_stack_top);
}

unsigned int get_next_tooth(unsigned int tooth) {
  return tooth == 120 ? 0 : tooth + 1;
}

void TIM3_int(void) { // slow timer for integration and schedule preperation
  TIM3->SR = 0;
  
  //upd phys values:
  unsigned int cur_alpha = alpha;

  if(count & 1)
    GPIOC->ODR &= ~(1 << LED_PIN_STM);
  else
    GPIOC->ODR |= (1 << LED_PIN_STM);

  w += a; //acceleration
  alpha += w; // angle
  
  alpha &= 0xffff;

  count += ((alpha<=0x8000 && cur_alpha>=0x8000) ? 1 : 0);
  
  // 546 = 65536 / 120
  
  //now make a TIM2 schedule

  unsigned int cur_tooth = cur_alpha / 546;
  unsigned int next_tooth = alpha / 546;

  //clear times in pending events (TIM2 did not finished tasks yet, let it proceed to this next time as first priority)
  if(ev_stack_bottom != ev_stack_top) {
    unsigned int i = ev_stack_bottom;
    while(1) {
      ev_stack[i].time = 0;
      if(i == ev_stack_top)
        break;
      i = next_stack_id(i);
    }
  }
    
  if(next_tooth != cur_tooth) {
/*
    unsigned int i0 = cur_tooth+1;//get_next_tooth(cur_tooth);
    for(unsigned int i=i0; i<=next_tooth; i++) {
      if(i>116)
        continue;
      uint32_t tooth_alpha = (uint32_t) i * 546 - cur_alpha;
      event ev = {(i & 1) ? ((uint32_t) 1 << PIN_CS_SENSOR) : ((uint32_t) 1 << (PIN_CS_SENSOR+16)), (tooth_alpha << 6) / w};
      insert_event(&ev);
    }
*/
    unsigned int i = get_next_tooth(cur_tooth);
    while(true) {
      if(i<=116) {
        uint32_t tooth_alpha;
        if((uint32_t) i * 546 > cur_alpha)
          tooth_alpha = (uint32_t) i * 546 - cur_alpha;
        else
          tooth_alpha = (uint32_t) i * 546 + (0xffff - cur_alpha);
        
        event ev = {(i & 1) ? ((uint32_t) 1 << PIN_CS_SENSOR) : ((uint32_t) 1 << (PIN_CS_SENSOR+16)), (tooth_alpha << 6) / w};
        insert_event(&ev);
      }
      if(i == next_tooth)
        break;
      i = get_next_tooth(i);
    }



  }

  if(alpha<=0x8000 && cur_alpha>=0x8000) { // injector 1 time
    unsigned int injector_alpha = 0xffff - cur_alpha;
    event ev = {1<<PIN_INJ0, ((uint32_t) injector_alpha << 6) / w};
    insert_event(&ev);
  }
  if(alpha>=injector1_duration && cur_alpha<=injector1_duration) {
    unsigned int injector_alpha = injector1_duration - cur_alpha;
    event ev = {1<<(PIN_INJ0+16), ((uint32_t) injector_alpha << 6) / w};
    insert_event(&ev);
  }
  if(alpha>=0x8000 && cur_alpha<=0x8000) { // injector 2 time
    unsigned int injector_alpha = 0x8000 - cur_alpha;
    event ev = {1<<PIN_INJ1, ((uint32_t) injector_alpha << 6) / w};
    insert_event(&ev);
  }
  if(alpha>=0x8000+injector2_duration && cur_alpha<=0x8000+injector2_duration) {
    unsigned int injector_alpha = 0x8000 + injector2_duration - cur_alpha;
    event ev = {1<<(PIN_INJ1+16), ((uint32_t) injector_alpha << 6) / w};
    insert_event(&ev);
  }

  if(ev_stack_top != ev_stack_bottom) {
    count3++;
    if(count3 & 1)
      GPIOA->ODR &= ~ ((uint32_t) 1 << PIN_4);
    else
      GPIOA->ODR |= (uint32_t) 1 << PIN_4;

    unsigned int t = ev_stack[ev_stack_bottom].time;
    TIM2->ARR = t == 0 ? 1 : t;
        
    TIM2->EGR = (uint16_t) 1;
    TIM2->CR1 |= (uint16_t) 1;
  }

}

void small_delay()
{
	for(volatile uint32_t i=0;i<13;i++);
}

void delay(uint32_t count)
{
	for(volatile uint32_t i=0;i<count;i++)
	  small_delay();
}

int main()
{
  //revert to default if we got here from bootloader via go
  ENTER_CRITICAL
  SCB_VTOR = 0x08000000; // set interrupt vector table to 0 address in code (not SRAM) segment (basically it is default setting)
  asm volatile("dsb"); // data sync barrier 
  LEAVE_CRITICAL

  // enable clock on GPIOA(0x04) and GPIOC (0x10) peripheral
  RCC_APB2ENR = 0x14;
  
  
  GPIOA->CRH &= ~(0x0f << ((MCO_PIN - 8) << 2));
  GPIOA->CRH |= APPOUT_MODE << ((MCO_PIN - 8) << 2);

  /* set LED pin output mode */


  GPIOC->CRH &= ~(0x0f << ((LED_PIN_STM - 8) << 2));
  GPIOC->CRH |= OUTPUT_MODE << ((LED_PIN_STM - 8) << 2);
  
  GPIOA->CRL &= ~(0x0f << (PIN_3 << 2));
  GPIOA->CRL |= OUTPUT_MODE << (PIN_3 << 2);

  GPIOA->CRL &= ~(0x0f << (PIN_4 << 2));
  GPIOA->CRL |= OUTPUT_MODE << (PIN_4 << 2);
  
  GPIOA->CRL &= ~(0x0f << (PIN_INJ1 << 2));
  GPIOA->CRL |= OUTPUT_MODE << (PIN_INJ1 << 2);
  
  GPIOA->CRL &= ~(0x0f << (PIN_INJ0 << 2));
  GPIOA->CRL |= OUTPUT_MODE << (PIN_INJ0 << 2);
  
  GPIOA->CRL &= ~(0x0f << (PIN_CS_SENSOR << 2));
  GPIOA->CRL |= OUTPUT_MODE << (PIN_CS_SENSOR << 2);

//THERE IS SOME MESS WITH PORTC14 PORTC15 I NEVER SUCCEEDED TO RUN THEM
/*
  GPIOC->CRH &= ~(0x0f << ((PIN_14 - 8) << 2));
  GPIOC->CRH |= OUTPUT_MODE << ((PIN_14 - 8) << 2);
  GPIOC->CRH &= ~(0x0f << ((PIN_15 - 8) << 2));
  GPIOC->CRH |= OUTPUT_MODE << ((PIN_15 - 8) << 2);
*/

  #ifdef USE_HSE
  RCC_CR |= (1 << 16UL); //HSE ON
  while((RCC_CR & (1 << 17UL)) == 0); // wait for HSE to become stable
  #endif

  FLASH_ACR |= 0b10010; // prefetch + two wait states 
  
  #ifdef USE_HSE
  RCC_CFGR |= (MCOHSE | USBPRE | PPRE1 | PPRE2 | ADCPRE | HPRE | PLLX8 | PLLSRCHSE);
  //RCC_CFGR |= (MCO | USBPRE | PPRE1 | PPRE2 | ADCPRE | HPRE | PLLX4 | PLLSRCHSE);
  #else
  RCC_CFGR |= (MCOHSI | USBPRE | PPRE1 | PPRE2 | ADCPRE | HPRE | PLLX16);
  #endif
  
  //enable PLL
  RCC_CR |= PLLON;
  while(1) {
    if(RCC_CR & PLLRDY) // stable
      break;
  }
  
  RCC_CFGR |= 0b00000000000000000000000000000010;
  while((RCC_CFGR & 0b1100) != 0b1000); //stabilize


	//setup RTC
	RCC_APB1ENR |= (1 << 28UL) + (1 << 27UL); // PWR clock enable, Backup clock enable
	PWR_CR |= (1 << 8UL); // write to DBCR enable
  
/*
  small_delay();
  small_delay();
  small_delay();
  RCC_BDCR |= 1UL; // enable LSE
  while((RCC_BDCR & 0b10) == 0); // wait for LSE stabilization

  small_delay();
  RCC_BDCR |= (0b01 << 8UL); // set LSE for RTC
  RCC_BDCR |= (1 << 15UL); // enable RTC
  while((RTC->CRL & (1 << (uint16_t) 5)) == 0);

  small_delay();
  RTC->CRL |= (1 << (uint16_t) 4);
  RTC->PRLL = (uint16_t) 2048;
  RTC->PRLH = (uint16_t) 0;
  RTC->ALRL = (uint16_t) 0xffff;
  RTC->ALRH = (uint16_t) 0xffff;
  RTC->CRL &= ~(1 << (uint16_t) 4);
  while((RTC->CRL & (1 << (uint16_t) 5)) == 0);
*/

  small_delay();
  //enable TIM3 clock
  RCC_APB1ENR |= (1 << 1UL); // TIM3
  TIM3->CR1 = (uint16_t) 0;
  TIM3->CR1 |= (uint16_t) 0b10000100;
  TIM3->DIER = (uint16_t) 1;
  TIM3->PSC = (uint16_t) 0x0200; // 64MHz/(16*16*2)/PRE1(16) = 8 kHz
  TIM3->EGR |= (uint16_t) 1;

  //enbale TIM2 clock
  RCC_APB1ENR |= 1; // TIM2
  TIM2->CR1 = (uint16_t) 0;
  TIM2->CR1 |= (uint16_t) 0b00000100;
  TIM2->DIER = (uint16_t) 1;
  TIM2->PSC = (uint16_t) 0x0010; // 64MHz/(16)/PRE1(16) = 256 kHz

  //enable interrupts in NVIC
  NVIC_ISER0 |= (1 << 29UL); // IRQ #29 is TIM3
  NVIC_ISER0 |= (1 << 28UL); // IRQ #28 is TIM2

  //reset pending states for the above interrupts
  NVIC_ICPR0 = NVIC_ISER0;

  count = 0;
  count2 = 0;
  count3 = 0;
  ev_stack_bottom = 0;
  ev_stack_top = 0;
  tooth_change_count=0;
  t2_loc=0;
  cur_event_id=0;
  a=0;
  w=111;
  alpha=0;

  injector1_duration = 1013;
  injector2_duration = 1013;

  for(unsigned int i=0;i<EVENTS_STACK_SIZE;i++) {
    ev_stack[i].time = 3+i;
    ev_stack[i].bsr = (i & 1) ? ((uint32_t) 1 << PIN_CS_SENSOR) : ((uint32_t) 1 << (PIN_CS_SENSOR+16));
  }

  TIM3->ARR = (uint16_t) 1; // count to 1
  TIM3->CR1 |= (uint16_t) 1;

  TIM2->ARR = (uint16_t) 1; // count to 1

  for(int i=0;i<33;i++)
    delay(3333);
    
  int dir=1;
  while(1) {
    delay(3333);
    
    if(w>1024) {
      injector1_duration = 1534;
      injector2_duration = 1537;
      dir=-1;
    }
    if(w<103) {
      injector1_duration = 13097;
      injector2_duration = 13196;
      dir=1;
    }
    
    w+=dir;    
  }
  
}
