#ifndef _APP_STATE_H
#define _APP_STATE_H

typedef enum
{
  APP_STATE_BOOT = 0,
  APP_STATE_IDLE,
  APP_STATE_OUTPUT,
  APP_STATE_CHARGING,
  APP_STATE_FAULT
} AppState;

void AppState_Init(void);
void AppState_Update(void);
AppState AppState_Get(void);

#endif
