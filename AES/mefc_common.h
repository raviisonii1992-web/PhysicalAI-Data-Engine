#ifndef I_MEFC_COMMON_H
#define I_MEFC_COMMON_H

#include "dstdint.h"
#include "dstdbool.h"
#include "dstring.h"

#ifdef __cplusplus
extern "C"{
#endif

/* crc initail value */
#define CRC_INITSEED  0XFFFFFFFFu

/**
 * CRC status of the signal
 */
enum MEFC_CRC_check_state_E
{
    MEFC_CRC_UNKNOWN = 0u,
    MEFC_CRC_CORRECT,
    MEFC_CRC_INCORRECT
};

struct MEFC_serl_mapping_S
{
    /* Do not change the order of the items in this structure.
     * There is no padding loss */
    u8 spi_id;
    u16 serl_id;
    u16 data_length;
};

#define MEFC_VERSION_V1_EQ4    1
#define MEFC_VERSION_V2_EQ6L   2
#define MEFC_VERSION_V3_EQ4    3
#define MEFC_VERSION_V4_EQ6L   4
#define MEFC_VERSION_V5_EQ6L   5
#define MEFC_VERSION_V6_EQ6L   6

enum MEFC_valeo_version_E
{
    /* FORBIDDEN: Do not change the order of the enums here. They are used for data recording. */
    MEFC_VALEO_EQ_UNKNOWN = 0,
    MEFC_VALEO_V1_EQ4     = MEFC_VERSION_V1_EQ4,   /* For Valeo standard EQ4 version used by Renault, Geely, VF, BYD, Lynk & Co */
    MEFC_VALEO_V2_EQ6L    = MEFC_VERSION_V2_EQ6L,  /* For Valeo standard EQ6 version used by V446K/HKMC */
    MEFC_VALEO_V3_EQ4     = MEFC_VERSION_V3_EQ4,   /* For EQ4 version used by MFK100 */
    MEFC_VALEO_V4_EQ6L    = MEFC_VERSION_V4_EQ6L,  /* For EQ6 version used by V446K */
    MEFC_VALEO_V5_EQ6L    = MEFC_VERSION_V5_EQ6L,  /* For EQ6 version used by VW KSS */
    MEFC_VALEO_V6_EQ6L    = MEFC_VERSION_V6_EQ6L   /* For EQ6 version used by Cherry */
};

enum MEFC_CRC_check_state_E MEFC_ValidateCRC(const u8* data, const u32 nBytes, const u32 crc, const enum MEFC_CRC_check_state_E current_crc_state);

u32 MEFC_Get_Crc(const u8* data, const u32 nBytes, const u32 crc_InitSeed);

enum MEFC_CRC_check_state_E MEFC_ValidateCRC_Computed(const u32 crc,
                                                     const u32 crc_InitSeed,
                                                     const enum MEFC_CRC_check_state_E current_crc_state);

si64 MEFC_ParseSignedValue(const u64 value, const u8 length_bits);

#ifdef __cplusplus
}
#endif

#endif /* I_MEFC_COMMON_H */
