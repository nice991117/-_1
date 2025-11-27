#ifndef _GPIO_H
#define _GPIO_H





void   Gpio_Init(void);



//#define ADC_0_GPIO      LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_1, LL_GPIO_MODE_ANALOG)
//#define ADC_1_GPIO      LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_3, LL_GPIO_MODE_ANALOG)
//#define ADC_2_GPIO      LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_4, LL_GPIO_MODE_ANALOG)
//#define ADC_3_GPIO      LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_6, LL_GPIO_MODE_ANALOG)
//#define ADC_4_GPIO      LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_7, LL_GPIO_MODE_ANALOG)
//#define ADC_5_GPIO      LL_GPIO_SetPinMode(GPIOC, LL_GPIO_PIN_0, LL_GPIO_MODE_ANALOG)
//#define ADC_6_GPIO      LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_6, LL_GPIO_MODE_ANALOG)
//#define ADC_7_GPIO      LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_0, LL_GPIO_MODE_ANALOG)


#define ADC_0_GPIO      ;
#define ADC_1_GPIO      ;
#define ADC_2_GPIO      ;
#define ADC_3_GPIO      ;
#define ADC_4_GPIO      ;
#define ADC_5_GPIO      ;
#define ADC_6_GPIO      ;
#define ADC_7_GPIO      ;



//输出模拟口转数字口
void   OUT_IO_ATUO_DIGA(void);


//输出数字口转模拟口
void   OUT_IO_DIGA_ATUO(void);


#endif


