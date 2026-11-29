/**
 * Missing types to parse ScaLa structures.
 * Obs.: There is more than one Platform_Types.h file in the ScaLa repository,
 *       for example in: <path\to>\proj1432_ap_dai_src\01_SrcCode\APU\src\Operation\ALGO\autosar,
 *       but they don't parse properly by asp_lib.CHeaderParser.
 */

#ifndef I_PLATFORM_TYPES_H
#define I_PLATFORM_TYPES_H

#include <stdint.h>
#include <float.h>

typedef unsigned char       uint8;
typedef unsigned short      u16;
typedef unsigned short      uint16;
typedef unsigned int        u32;
typedef unsigned int        uint32;
typedef char                sint8;
typedef signed int          sint32;
typedef signed short        sint16;
typedef float float32;

#endif  /* I_PLATFORM_TYPES_H */
