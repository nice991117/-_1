#include "user.h"



//uint8_t   Key_En;
//uint8_t   Key_Xd;


//uint8_t   Mic_En;
//uint8_t   Mic_Xd;


//uint8_t   Usb_En;
//uint8_t   Usb_Xd;

//uint16_t  Usb_Ad_Volt;







//void   Power_Rest_Scan(void)
//{

//   if(!CHRG_IO){ Usb_En = 1; } 
//	 if(MIC_IO)  { Mic_En = 1; }
//	 if(!KEY_IO) { Key_En = 1; }

//}



//void   Mic_Scan(void)
//{
//   if(!Mic_En)
//   {
//	    if(!MIC_IO)
//			{
//			    Mic_En = 0;
//				  Out_Stop();
//				
//			}else{Mic_Xd = 0; }
//	 }
//	 else
//	 { 
//	    if(MIC_IO)
//			{
//			  if(Mic_Xd < 1){Mic_Xd++;}
//				else{
//				    Mic_Xd = 0;
//					  Mic_En = 1;
//				}
//			}else{Mic_Xd = 0;}
//	 
//	 }

//}


//void   Key_Scan(void)
//{
//   
//	 if(Key_En)
//	 {
//	    if(KEY_IO)
//			{
//			  Key_En = 0;
//			}else{Key_Xd = 0;}
//	 
//	 }
//	 else
//	 {
//	    if(!KEY_IO)
//			{
//			   if(Key_Xd < 1){Key_Xd++;}
//				 else
//				 {
//				    Key_Xd = 0;
//					  Key_En = 1;
//				 }
//			}
//	    else{Key_Xd = 0; }
//	 
//	 }


//}


//void   Usb_Scan(void)
//{
//   
//	if(Usb_En)
//	{
//#if  0
//	  if(!USB_IO)
//#else
//    if(Usb_Ad_Volt < 500)

//#endif
//	 {
//	   if(Usb_Xd < 5){Usb_Xd++;}
//		 else
//		 {
//		    Usb_Xd = 0;
//		    Usb_En = 0;
//		 }
//	 
//	 }else{Usb_Xd = 0; }	
// 
//  }
//	else
//	{
//#if  0
//	  if(USB_IO)
//#else
//   if(Usb_Ad_Volt >= 500)
//#endif	
//	 {
//	   if(Usb_Xd < 5){Usb_Xd++;}
//		 else
//		 {
//		    Usb_Xd = 0;
//		    Usb_En = 1;
//		 }
//	 
//	 }else{Usb_Xd = 0; }	
//	
//	
//	
//	}
//}











