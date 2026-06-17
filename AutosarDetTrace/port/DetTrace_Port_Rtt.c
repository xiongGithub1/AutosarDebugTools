#include "DetTrace_Port.h"
#include "SEGGER_RTT.h"

void DetTrace_Port_Lock(void)
{
}

void DetTrace_Port_Unlock(void)
{
}

void DetTrace_Port_WriteString(const char *text)
{
  (void)SEGGER_RTT_WriteString(0u, text);
}

uint32 DetTrace_Port_GetTimestamp(void)
{
  return 0u;
}
