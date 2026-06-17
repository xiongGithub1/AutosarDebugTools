# Board porting guide

`AutosarDetTrace` uses a strict split:

- Core: call-chain stack, DET formatting, module/error decode.
- Port: one board-specific output backend.

The core must not know UART pins, UART instance, clock source, or baud rate.

## Board choices

| Chip family | Suggested output first | Board-specific output later |
| --- | --- | --- |
| NXP S32K1xx | SEGGER RTT | LPUART0/1/2 polling TX |
| Infineon TC2xx/TC3xx | debugger/UART backend if available | ASCLIN UART polling TX |
| Any AUTOSAR target | existing debug print function | user-supplied `DetTrace_Port_WriteString()` |

## NXP S32K pattern

Create a file such as:

```text
DetTrace_Port_NxpS32k_Lpuart.c
```

Keep these decisions in that file or in MCAL configuration:

- LPUART instance: `LPUART0`, `LPUART1`, or `LPUART2`
- TX/RX pins and mux mode from `Port_Cfg.c`
- clock source and baud rate
- blocking or non-blocking TX behavior

The trace core only calls:

```c
DetTrace_Port_WriteString("...");
```

## Infineon TC3xx pattern

Create a file such as:

```text
DetTrace_Port_InfineonTc3xx_Asclin.c
```

Keep these decisions in that file or in MCAL/board configuration:

- ASCLIN instance: for example `ASCLIN0`, `ASCLIN1`, etc.
- TX/RX pin routing
- baud rate and oversampling
- polling TX FIFO write

## Recommended runtime behavior

- Use polling TX in early debug versions. DET can fire before OS scheduling is healthy.
- Avoid dynamic allocation and heavy `printf`.
- Keep interrupts disabled for the shortest possible time, or skip locking if the output backend is already safe.
- In production builds set `DETTRACE_ENABLED STD_OFF` or remove the source files from the build.

## Pin configuration rule

Do not put pin numbers in `DetTrace.c`.
Pin selection is board ownership, not DET ownership.

Good:

```text
port/DetTrace_Port_NxpS32k_Lpuart2_PTC7.c
port/DetTrace_Port_InfineonTc3xx_Asclin0_P14_0.c
```

Avoid:

```text
src/DetTrace.c contains #define TX_PIN ...
```

