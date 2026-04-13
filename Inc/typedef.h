#ifndef _TYPEDEF_H
#define _TYPEDEF_H

///////////////////////////////////////////////////////////////////////////////
#define  ADC_CH_PB1                     0X00
#define  ADC_CH_PA3                     0X01
#define  ADC_CH_PA4                     0X02
#define  ADC_CH_PA6                     0X03
#define  ADC_CH_PA7                     0X04
#define  ADC_CH_PC0                     0X05
#define  ADC_CH_PB6                     0X06
#define  ADC_CH_PB0                     0X07

#define  ADC_CH_TS_VIN                  0X08
#define  ADC_CH_VREFINT                 0X09             
//////////////////////////////////////////////////////////////////////////////






#define    KEY_PORT              GPIOB
#define    KEY_PIN               LL_GPIO_PIN_3

#define    USB_PORT              GPIOA
#define    USB_PIN               LL_GPIO_PIN_6

#define    CHRG_PORT             GPIOA
#define    CHRG_PIN              LL_GPIO_PIN_7

#define    MIC_PORT             GPIOA
#define    MIC_PIN              LL_GPIO_PIN_4

#define    MOS1_PORT            GPIOA
#define    MOS1_PIN             LL_GPIO_PIN_5

#define   HEAT_PORT            GPIOA
#define   HEAT_PIN             LL_GPIO_PIN_6

//#define    MOS2_PORT            GPIOC
//#define    MOS2_PIN             LL_GPIO_PIN_1






#define    MIC_IO                LL_GPIO_IsInputPinSet(MIC_PORT,MIC_PIN)
#define    CHRG_IO               LL_GPIO_IsInputPinSet(CHRG_PORT,CHRG_PIN)  
#define    USB_IO                LL_GPIO_IsInputPinSet(USB_PORT,USB_PIN)  
#define    KEY_IO                LL_GPIO_IsInputPinSet(KEY_PORT,KEY_PIN)  
#define    HEAT_1_IO             LL_GPIO_IsInputPinSet(HEAT_PORT,HEAT_PIN)
//#define    HEAT_2_IO             LL_GPIO_IsInputPinSet(GPIOB,LL_GPIO_PIN_6)


#define    MOS1_ON               {WRITE_REG(MOS1_PORT->BRR,MOS1_PIN);    }     
#define    MOS1_OFF              {WRITE_REG(MOS1_PORT->BSRR,MOS1_PIN);   }
															   
//#define    MOS2_ON               {WRITE_REG(MOS2_PORT->BRR,MOS2_PIN);    }     
//#define    MOS2_OFF              {WRITE_REG(MOS2_PORT->BSRR,MOS2_PIN);   }


#define    BAT_CHANNEL          ADC_CH_VREFINT
#define    OUT1_CHANNEL         ADC_CH_PC0
//#define    OUT2_CHANNEL         ADC_CH_PB6
#define    USB_CHANNEL          ADC_CH_PA6

#endif




