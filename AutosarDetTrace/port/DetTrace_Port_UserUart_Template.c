#include "DetTrace_Port.h"

/*
 * Board-specific UART template.
 *
 * Keep pin mux, UART instance, clock source, and baud rate in this port file
 * or in the normal MCAL/Port/UART configuration for the selected board.
 */

static void DetTrace_Port_WriteChar(char ch)
{
  DETTRACE_DUMMY_STATEMENT(ch);

  /*
   * Example shape only:
   * 1. Wait until TX data register is empty.
   * 2. Write ch to UART TX register.
   *
   * NXP S32K: implement with LPUARTx or your MCAL UART/Lin backend.
   * Infineon TC3xx: implement with ASCLIN UART backend.
   */
}

void DetTrace_Port_Lock(void)
{
  /*
   * Optional: suspend interrupts or use an AUTOSAR exclusive area.
   * Keep this short. DET may be called from task or ISR context.
   */
}

void DetTrace_Port_Unlock(void)
{
}

void DetTrace_Port_WriteString(const char *text)
{
  while ((text != NULL_PTR) && (*text != '\0'))
  {
    DetTrace_Port_WriteChar(*text);
    text++;
  }
}

uint32 DetTrace_Port_GetTimestamp(void)
{
  return 0u;
}
