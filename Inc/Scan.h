#ifndef _SCAN_H
#define _SCAN_H




extern uint8_t   Key_En;
extern uint8_t   Key_Xd;
extern uint8_t   Mic_En;
extern uint8_t   Mic_Xd;
extern uint8_t   Usb_En;
extern uint8_t   Usb_Xd;
extern uint16_t  Usb_Ad_Volt;



void   Power_Rest_Scan(void);
void   Out_Stop(void);
void   Mic_Scan(void);
void   Key_Scan(void);
void   Usb_Scan(void);








#endif



