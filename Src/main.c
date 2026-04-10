#include <stdint.h>

#include "main.h"
#include "app.h"

int main(void)
{
  App_Init();

  while(1)
  {
    App_Run();
  }
}

/**
  * @brief  Error handling function
  * @param  None
  * @retval None
  */
void Error_Handler(void)
{
  while (1)
  {
  }
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file锛歅ointer to the source file name
  * @param  line锛歛ssert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  while (1)
  {
  }
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT MS *****END OF FILE******************/
