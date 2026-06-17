#include "DetTrace.h"
#include "DetTrace_Port.h"

#if (DETTRACE_ENABLED == STD_ON)

typedef struct
{
  const char *functionName;
  const char *fileName;
  uint16 line;
} DetTrace_FrameType;

static DetTrace_FrameType DetTrace_Stack[DETTRACE_MAX_DEPTH];
static uint8 DetTrace_Depth;
static uint8 DetTrace_OverflowCount;

#if (DETTRACE_RECURSION_GUARD == STD_ON)
static boolean DetTrace_IsPrinting;
#endif

static boolean DetTrace_BeginReport(void);
static void DetTrace_EndReport(void);
static const char *DetTrace_ModuleName(uint16 moduleId);
static const char *DetTrace_ErrorName(uint16 moduleId, uint8 errorId);
static const char *DetTrace_Reason(uint16 moduleId, uint8 errorId);
static void DetTrace_PrintHeader(const char *kind, uint16 moduleId, uint8 instanceId, uint8 apiId, uint8 errorId);
static void DetTrace_PrintStack(void);
static void DetTrace_WriteUnsigned(uint32 value);
static void DetTrace_WriteHex8(uint8 value);
static void DetTrace_WriteHex16(uint16 value);
static void DetTrace_WriteString(const char *text);

void DetTrace_Init(void)
{
  DetTrace_Depth = 0u;
  DetTrace_OverflowCount = 0u;
#if (DETTRACE_RECURSION_GUARD == STD_ON)
  DetTrace_IsPrinting = FALSE;
#endif
}

void DetTrace_Enter(const char *functionName, const char *fileName, uint16 line)
{
  if (DetTrace_Depth < DETTRACE_MAX_DEPTH)
  {
    DetTrace_Stack[DetTrace_Depth].functionName = functionName;
    DetTrace_Stack[DetTrace_Depth].fileName = fileName;
    DetTrace_Stack[DetTrace_Depth].line = line;
    DetTrace_Depth++;
  }
  else
  {
    DetTrace_OverflowCount++;
  }
}

void DetTrace_Leave(const char *functionName)
{
  DETTRACE_DUMMY_STATEMENT(functionName);

  if (DetTrace_Depth > 0u)
  {
    DetTrace_Depth--;
  }
}

void DetTrace_Mark(const char *label, const char *fileName, uint16 line)
{
  DetTrace_Port_Lock();
  DetTrace_WriteString("[TRACE] ");
  DetTrace_WriteString(label);
  DetTrace_WriteString(" @ ");
  DetTrace_WriteString(fileName);
  DetTrace_WriteString(":");
  DetTrace_WriteUnsigned(line);
  DetTrace_WriteString("\r\n");
  DetTrace_Port_Unlock();
}

void DetTrace_ReportDet(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId)
{
  if (DetTrace_BeginReport() == TRUE)
  {
    DetTrace_PrintHeader("DET", ModuleId, InstanceId, ApiId, ErrorId);
    DetTrace_PrintStack();
    DetTrace_EndReport();
  }
}

void DetTrace_ReportRuntimeError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId)
{
  if (DetTrace_BeginReport() == TRUE)
  {
    DetTrace_PrintHeader("RUNTIME", ModuleId, InstanceId, ApiId, ErrorId);
    DetTrace_PrintStack();
    DetTrace_EndReport();
  }
}

void DetTrace_ReportTransientFault(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId)
{
  if (DetTrace_BeginReport() == TRUE)
  {
    DetTrace_PrintHeader("TRANSIENT", ModuleId, InstanceId, ApiId, ErrorId);
    DetTrace_PrintStack();
    DetTrace_EndReport();
  }
}

static boolean DetTrace_BeginReport(void)
{
#if (DETTRACE_RECURSION_GUARD == STD_ON)
  if (DetTrace_IsPrinting == TRUE)
  {
    return FALSE;
  }
  DetTrace_IsPrinting = TRUE;
#endif

  return TRUE;
}

static void DetTrace_EndReport(void)
{
#if (DETTRACE_RECURSION_GUARD == STD_ON)
  DetTrace_IsPrinting = FALSE;
#endif
}

static void DetTrace_PrintHeader(const char *kind, uint16 moduleId, uint8 instanceId, uint8 apiId, uint8 errorId)
{
  DetTrace_Port_Lock();

#if (DETTRACE_PRINT_TIMESTAMP == STD_ON)
  DetTrace_WriteString("[");
  DetTrace_WriteUnsigned(DetTrace_Port_GetTimestamp());
  DetTrace_WriteString("] ");
#endif

  DetTrace_WriteString("[");
  DetTrace_WriteString(kind);
  DetTrace_WriteString("] Module=");
  DetTrace_WriteString(DetTrace_ModuleName(moduleId));
  DetTrace_WriteString("(");
  DetTrace_WriteHex16(moduleId);
  DetTrace_WriteString(") Instance=");
  DetTrace_WriteUnsigned(instanceId);
  DetTrace_WriteString(" Api=");
  DetTrace_WriteHex8(apiId);
  DetTrace_WriteString(" Error=");
  DetTrace_WriteString(DetTrace_ErrorName(moduleId, errorId));
  DetTrace_WriteString("(");
  DetTrace_WriteHex8(errorId);
  DetTrace_WriteString(")\r\n");

  DetTrace_WriteString("[");
  DetTrace_WriteString(kind);
  DetTrace_WriteString("] Reason: ");
  DetTrace_WriteString(DetTrace_Reason(moduleId, errorId));
  DetTrace_WriteString("\r\n");

  DetTrace_Port_Unlock();
}

static void DetTrace_PrintStack(void)
{
  sint16 index;
  uint8 frameNo = 0u;

  DetTrace_Port_Lock();
  DetTrace_WriteString("[DET] Chain depth=");
  DetTrace_WriteUnsigned(DetTrace_Depth);
  if (DetTrace_OverflowCount > 0u)
  {
    DetTrace_WriteString(" overflow=");
    DetTrace_WriteUnsigned(DetTrace_OverflowCount);
  }
  DetTrace_WriteString("\r\n");

  for (index = ((sint16)DetTrace_Depth) - 1; index >= 0; index--)
  {
    DetTrace_WriteString("  #");
    DetTrace_WriteUnsigned(frameNo);
    DetTrace_WriteString(" ");
    DetTrace_WriteString(DetTrace_Stack[index].functionName);

#if (DETTRACE_PRINT_FILE_LINE == STD_ON)
    DetTrace_WriteString(" @ ");
    DetTrace_WriteString(DetTrace_Stack[index].fileName);
    DetTrace_WriteString(":");
    DetTrace_WriteUnsigned(DetTrace_Stack[index].line);
#endif

    DetTrace_WriteString("\r\n");
    frameNo++;
  }

  DetTrace_WriteString("\r\n");
  DetTrace_Port_Unlock();
}

static const char *DetTrace_ModuleName(uint16 moduleId)
{
  switch (moduleId)
  {
    case 1u: return "Os";
    case 2u: return "Rte";
    case 10u: return "EcuM";
    case 12u: return "ComM";
    case 15u: return "Det";
    case 35u: return "CanTp";
    case 42u: return "BswM";
    case 43u: return "WdgIf";
    case 50u: return "Com";
    case 51u: return "PduR";
    case 53u: return "Dcm";
    case 54u: return "Dem";
    case 60u: return "CanIf";
    case 80u: return "Can";
    case 82u: return "Lin";
    case 83u: return "Spi";
    case 90u: return "Eep";
    case 101u: return "Mcu";
    case 102u: return "Wdg";
    case 120u: return "Dio";
    case 121u: return "Pwm";
    case 122u: return "Icu";
    case 123u: return "Adc";
    case 124u: return "Port";
    case 255u: return "VendorSpecific";
    default: return "UnknownModule";
  }
}

static const char *DetTrace_ErrorName(uint16 moduleId, uint8 errorId)
{
  if (moduleId == 2u)
  {
    switch (errorId)
    {
      case 0x01u: return "RTE_E_DET_ILLEGAL_SIGNAL_ID";
      case 0x02u: return "RTE_E_DET_ILLEGAL_VARIANT_CRITERION_VALUE";
      case 0x05u: return "RTE_E_DET_ILLEGAL_NESTED_EXCLUSIVE_AREA";
      case 0x07u: return "RTE_E_DET_UNINIT";
      case 0x20u: return "RTE_E_DET_MODEARGUMENT";
      case 0x21u: return "RTE_E_DET_TRIGGERDISABLECOUNTER";
      case 0x22u: return "RTE_E_DET_TRANSITIONSTATE";
      case 0x23u: return "RTE_E_DET_BLOCKSIZECHECK";
      case 0x24u: return "RTE_E_DET_MULTICORE_STARTUP";
      case 0x25u: return "RTE_E_DET_MODESTATE";
      default: break;
    }
  }

  if (moduleId == 15u)
  {
    switch (errorId)
    {
      case 0x01u: return "DET_E_PARAM_POINTER";
      case 0x02u: return "DET_E_WRONG_MODULE";
      case 0x03u: return "DET_E_WRONG_INSTANCE";
      case 0x04u: return "DET_E_WRONG_API";
      case 0x05u: return "DET_E_WRONG_ERROR";
      default: break;
    }
  }

  return "UNKNOWN_ERROR";
}

static const char *DetTrace_Reason(uint16 moduleId, uint8 errorId)
{
  if ((moduleId == 2u) && (errorId == 0x07u))
  {
    return "RTE or module API was called before initialization, or startup order is wrong.";
  }
  if ((moduleId == 2u) && (errorId == 0x05u))
  {
    return "Nested exclusive area usage is illegal; check lock/unlock pairing.";
  }
  if ((moduleId == 2u) && (errorId == 0x23u))
  {
    return "RTE data block size check failed; check generated config and sender/receiver type sizes.";
  }
  if (moduleId == 15u)
  {
    return "DET internal parameter validation failed.";
  }

  return "Module-specific error. Decode ApiId/ErrorId with the module header or generated Cfg file.";
}

static void DetTrace_WriteString(const char *text)
{
  if (text == NULL_PTR)
  {
    DetTrace_Port_WriteString("<null>");
  }
  else
  {
    DetTrace_Port_WriteString(text);
  }
}

static void DetTrace_WriteUnsigned(uint32 value)
{
  char buffer[DETTRACE_OUTPUT_BUFFER_SIZE];
  uint8 index = 0u;
  uint8 writeIndex;

  if (value == 0u)
  {
    DetTrace_Port_WriteString("0");
    return;
  }

  while ((value > 0u) && (index < DETTRACE_OUTPUT_BUFFER_SIZE))
  {
    buffer[index] = (char)('0' + (value % 10u));
    value = value / 10u;
    index++;
  }

  while (index > 0u)
  {
    writeIndex = index - 1u;
    buffer[writeIndex + 1u] = '\0';
    DetTrace_Port_WriteString(&buffer[writeIndex]);
    index--;
  }
}

static void DetTrace_WriteHexNibble(uint8 value)
{
  char text[2];
  value &= 0x0Fu;
  text[0] = (char)((value < 10u) ? ('0' + value) : ('A' + value - 10u));
  text[1] = '\0';
  DetTrace_Port_WriteString(text);
}

static void DetTrace_WriteHex8(uint8 value)
{
  DetTrace_Port_WriteString("0x");
  DetTrace_WriteHexNibble((uint8)(value >> 4u));
  DetTrace_WriteHexNibble(value);
}

static void DetTrace_WriteHex16(uint16 value)
{
  DetTrace_Port_WriteString("0x");
  DetTrace_WriteHexNibble((uint8)(value >> 12u));
  DetTrace_WriteHexNibble((uint8)(value >> 8u));
  DetTrace_WriteHexNibble((uint8)(value >> 4u));
  DetTrace_WriteHexNibble((uint8)value);
}

#endif /* DETTRACE_ENABLED */
