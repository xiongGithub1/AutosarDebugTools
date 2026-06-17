# AutosarDetTrace

`AutosarDetTrace` is a small portable DET tracing helper for AUTOSAR Classic projects.
It is designed for debug builds where a DET error should print:

- `ModuleId / InstanceId / ApiId / ErrorId`
- decoded module/error names when known
- current runtime call chain
- optional file and line information from instrumented functions

The core is chip-independent. Board-specific output is isolated in the `port/` layer.
For NXP S32K you can use RTT first, then add an LPUART port. For Infineon TC3xx/AURIX,
add an ASCLIN/UART port without touching the trace core.

## Architecture

```text
Det_ReportError()
  -> DetTrace_ReportDet()
      -> DetTrace core: format + call-chain snapshot
          -> DetTrace_Port_WriteString()
              -> RTT / LPUART / ASCLIN / any board UART
```

## Integration

1. Add these files to the debug build.
2. Add `include/` and `port/` to the include path.
3. Add one output backend, for example `port/DetTrace_Port_Rtt.c`.
4. Include `DetTrace.h` in the active `Det.c`.
5. Call `DetTrace_ReportDet(ModuleId, InstanceId, ApiId, ErrorId);` at the start of `Det_ReportError()`.
6. Add `DETTRACE_ENTER();` and `DETTRACE_LEAVE();` to key app and integration functions.

Suggested first instrumentation targets:

- `StartApplication.c`
- `BswInit.c`
- `adcTask.c`
- `canTask.c`
- `IoHwab_adc.c`
- BSW callout stubs such as `EcuM_Callout_Stubs.c`, `Dcm_Callout_Stubs.c`

## Why explicit call-chain macros

Automatic stack unwinding is fragile on embedded AUTOSAR targets. It depends on compiler,
optimization level, frame-pointer settings, linker map availability, and interrupt context.
The explicit `DETTRACE_ENTER/LEAVE` stack is boring in the best way: predictable, cheap, and
portable across NXP, Infineon, IAR, GCC, and other toolchains.

## Example output

```text
[DET] Module=RTE(0x0002) Instance=0 Api=0x0A Error=RTE_E_DET_UNINIT(0x07)
[DET] Reason: API called before RTE/module initialization, or wrong startup order.
[DET] Chain depth=5
  #0 Det_ReportError
  #1 Rte_Write_adcTask_AdcValue @ adcTask.c:82
  #2 adcTask_10msRunnable @ adcTask.c:41
  #3 OsAppTask_Main @ OsAppTask.c:58
  #4 StartApplication @ StartApplication.c:121
```

## Porting rule

Keep chip-specific code out of `src/DetTrace.c`.
Only implement these functions per board:

```c
void DetTrace_Port_Lock(void);
void DetTrace_Port_Unlock(void);
void DetTrace_Port_WriteString(const char *text);
uint32 DetTrace_Port_GetTimestamp(void);
```

For a new chip, create a file like:

- `DetTrace_Port_NxpS32k_Lpuart.c`
- `DetTrace_Port_InfineonTc3xx_Asclin.c`

Pin mux, baud rate, clock source, and UART instance belong in that board port file or in the
existing MCU/Port/UART configuration.

