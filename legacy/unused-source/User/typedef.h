#ifndef _TYPEDEF_H
#define _TYPEDEF_H








#define    HEAT_PORT             GPIOA
#define    HEAT_PIN              LL_GPIO_PIN_3




#define    KEY_PORT              GPIOA
#define    KEY_PIN               LL_GPIO_PIN_5


#define    USB_PORT              GPIOA
#define    USB_PIN               LL_GPIO_PIN_7


#define    CHRG_PORT             GPIOA
#define    CHRG_PIN              LL_GPIO_PIN_6



#define    MIC_PORT             GPIOA
#define    MIC_PIN              LL_GPIO_PIN_1




     



#define    BAT_CHANNEL         9
#define    OUT_CHANNEL         1
#define    USB_CHANNEL         4


#define    HEAT_IO             LL_GPIO_IsInputPinSet(HEAT_PORT,HEAT_PIN)
#define    MIC_IO              LL_GPIO_IsInputPinSet(MIC_PORT,MIC_PIN)
#define    CHRG_IO             LL_GPIO_IsInputPinSet(CHRG_PORT,CHRG_PIN)  
#define    USB_IO              LL_GPIO_IsInputPinSet(USB_PORT,USB_PIN)  
#define    KEY_IO              LL_GPIO_IsInputPinSet(KEY_PORT,KEY_PIN)  


#define   MOS_ON              {WRITE_REG(GPIOA->BRR,LL_GPIO_PIN_4);    }
#define   MOS_OFF             {WRITE_REG(GPIOA->BSRR,LL_GPIO_PIN_4);   }



void   Sys_Init(void);
#endif

