#ifndef DETTRACE_PORT_H
#define DETTRACE_PORT_H

#include "DetTrace_Cfg.h"

void DetTrace_Port_Lock(void);
void DetTrace_Port_Unlock(void);
void DetTrace_Port_WriteString(const char *text);
uint32 DetTrace_Port_GetTimestamp(void);

#endif /* DETTRACE_PORT_H */
