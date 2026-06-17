# DET integration patch

This is the minimal integration point for an AUTOSAR DET module.

## Include

Add near the other includes in the active `Det.c`:

```c
#include "DetTrace.h"
```

## Development errors

At the top of `Det_ReportError()`, before the original code can enter an endless loop:

```c
DetTrace_ReportDet(ModuleId, InstanceId, ApiId, ErrorId);
```

## Runtime errors

At the top of `Det_ReportRuntimeError()`:

```c
DetTrace_ReportRuntimeError(ModuleId, InstanceId, ApiId, ErrorId);
```

## Transient faults

At the top of `Det_ReportTransientFault()`:

```c
DetTrace_ReportTransientFault(ModuleId, InstanceId, ApiId, ErrorId);
```

## Function instrumentation

Add this pattern to app-level functions you care about:

```c
void adcTask_10msRunnable(void)
{
  DETTRACE_ENTER();

  /* existing function body */

  DETTRACE_LEAVE();
}
```

For functions with multiple return paths, prefer a single `cleanup:` label:

```c
Std_ReturnType SomeFunction(void)
{
  Std_ReturnType ret = E_OK;
  DETTRACE_ENTER();

  if (/* error */)
  {
    ret = E_NOT_OK;
    goto cleanup;
  }

cleanup:
  DETTRACE_LEAVE();
  return ret;
}
```

## Practical warning

`Det_ReportError()` may be called from ISR context and may enter `Det_EndlessLoop()`.
Keep the output backend polling-based, short, and non-blocking enough for your board.
