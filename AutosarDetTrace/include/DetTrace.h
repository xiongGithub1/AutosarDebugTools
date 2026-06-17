#ifndef DETTRACE_H
#define DETTRACE_H

#include "DetTrace_Cfg.h"

#if (DETTRACE_ENABLED == STD_ON)

#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#define DETTRACE_FUNC_NAME __func__
#elif defined(__ICCARM__) || defined(__GNUC__)
#define DETTRACE_FUNC_NAME __FUNCTION__
#else
#define DETTRACE_FUNC_NAME "?"
#endif

#define DETTRACE_ENTER() DetTrace_Enter(DETTRACE_FUNC_NAME, __FILE__, (uint16)__LINE__)
#define DETTRACE_LEAVE() DetTrace_Leave(DETTRACE_FUNC_NAME)
#define DETTRACE_MARK(label) DetTrace_Mark((label), __FILE__, (uint16)__LINE__)

void DetTrace_Init(void);
void DetTrace_Enter(const char *functionName, const char *fileName, uint16 line);
void DetTrace_Leave(const char *functionName);
void DetTrace_Mark(const char *label, const char *fileName, uint16 line);
void DetTrace_ReportDet(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId);
void DetTrace_ReportRuntimeError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId);
void DetTrace_ReportTransientFault(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId);

#else

#define DETTRACE_ENTER() do { } while (0)
#define DETTRACE_LEAVE() do { } while (0)
#define DETTRACE_MARK(label) do { DETTRACE_DUMMY_STATEMENT(label); } while (0)
#define DetTrace_Init() do { } while (0)
#define DetTrace_ReportDet(ModuleId, InstanceId, ApiId, ErrorId) do { \
  DETTRACE_DUMMY_STATEMENT(ModuleId); \
  DETTRACE_DUMMY_STATEMENT(InstanceId); \
  DETTRACE_DUMMY_STATEMENT(ApiId); \
  DETTRACE_DUMMY_STATEMENT(ErrorId); \
} while (0)
#define DetTrace_ReportRuntimeError(ModuleId, InstanceId, ApiId, ErrorId) do { \
  DETTRACE_DUMMY_STATEMENT(ModuleId); \
  DETTRACE_DUMMY_STATEMENT(InstanceId); \
  DETTRACE_DUMMY_STATEMENT(ApiId); \
  DETTRACE_DUMMY_STATEMENT(ErrorId); \
} while (0)
#define DetTrace_ReportTransientFault(ModuleId, InstanceId, ApiId, ErrorId) do { \
  DETTRACE_DUMMY_STATEMENT(ModuleId); \
  DETTRACE_DUMMY_STATEMENT(InstanceId); \
  DETTRACE_DUMMY_STATEMENT(ApiId); \
  DETTRACE_DUMMY_STATEMENT(ErrorId); \
} while (0)

#endif

#endif /* DETTRACE_H */
