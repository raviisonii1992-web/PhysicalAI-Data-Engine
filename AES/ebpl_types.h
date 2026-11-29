/*============================================================================*/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/*============================================================================*/
/** \file ebpl_tet_tit_filter.h
 * \ingroup ebpl
 * \brief TET TIT filter
 */
#ifndef I_AEB_TYPES_H
#define I_AEB_TYPES_H

#include "dstdint.h"
#include "dfloat.h"
#include "dstdbool.h"

#include "capp.h"

#include "cafc.h"

#ifdef XEBPL_DBG_ENABLE
#include "objc.h"
#endif

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */
/**
 * \addtogroup ebpl
 * \{
 */
enum EBPL_max_command_type_E
{
    EBPL_MAX_NO_CMD = 0,
    EBPL_MAX_PRIMARY_CMD1,
    EBPL_MAX_SECONDARY_CMD,
    EBPL_MAX_PREFILL_CMD,
    EBPL_MAX_PARTIAL_CMD,
    EBPL_MAX_FULL_CMD,
};

enum EBPL_brake_command_type_E
{
    EBPL_NO_BRAKE_CMD = 0,
    EBPL_PREFILL_CMD = 1,
    EBPL_PARTIAL_BRAKE_CMD = 2,
    EBPL_FULL_BRAKE_CMD = 3,
    EBPL_BRAKE_CMD_LIMIT = 4
};

enum EBPL_warn_command_type_E
{
    EBPL_NO_WARN_CMD = 0,
    EBPL_PRIMARY_WARN_CMD = 1,
    EBPL_SECONDARY_WARN_CMD = 2,
    EBPL_WARN_CMD_LIMIT = 3
};

enum EBPL_state_E
{
    STATE_INITIAL = 0,
    STATE_PRIMARY_WARNING = 1,
    STATE_SECONDARY_WARNING = 2,
    STATE_PREFILL = 3,
    STATE_PARTIAL_BRAKE = 4,
    STATE_FULL_BRAKE = 5,
    STATE_OUT_OF_BOUNDS = 6,
    STATE_ABORTING = 7
};

enum EBPL_ttc_calculation_method_E
{
    EBPL_DELAY_START = 0,
    EBPL_DELAY_EXIT,
    EBPL_MATCH_VELOCITY,
    EBPL_METHOD_NOT_SET
};

struct EBPL_command_S
{
    u32 associated_target_id;
    si16 dbs_brake_cmps2;
    enum EBPL_brake_command_type_E braking_command;
    bool_T target_has_collision_if_no_brake;
    enum EBPL_warn_command_type_E warning_command;
};

struct EBPL_host_data_S
{
    f32 velocity_long_m_s;
    f32 acceleration_long_m_s2;
    f32 yaw_rate_rad_s;
    f32 host_width_m;
    u32 timestamp_us;
    enum CAPP_dr_dir_E veh_driving_dir;
};

struct EBPL_target_S
{
    struct CAFS_dt_intersection_pt_info_S pt_of_entry;
    struct CAFS_dt_intersection_pt_info_S pt_of_entry_rel;
    struct CAFS_dt_intersection_pt_info_S pt_of_exit;
    /**
     *  Target ID.
     *  Unit: -
     */
    u32 id;
    /**
     *  Time till pedicted collision
     *  between host and target.
     *  Unit: sec
     */
    f32 time_to_collision_s;
    /**
     *  Time till pedicted collision
     *  between host and target
     *  if we stopped braking now
     *  i.e. resumed normal driving with host acceleration = 0
     *  Unit: sec
     */
    f32 time_to_collision_no_brake_s;
    /**
     *  Host distance to predicted
     *  collision point with target.
     *  Unit: m
     */
    f32 distance_to_collision_m;
    /**
     *  Target speed.
     *  Unit: m/s
     */
    f32 speed_mps;
    /**
     *  Target orientation.
     *  Unit: radians
     *  range [-pi, pi]
     */
    f32 theta_rad;
    /**
     *  Target speed in longitidinal direction
     *  from perspective of the host vehicle.
     *  Unit: m/s
     */
    f32 abs_velocity_x_mps;
    /**
     *  Target speed in direction of the DT
     *  from perspective of the host vehicle at the
     *  predicted collision point.
     *  Unit: m/s
     */
    f32 projected_velocity_collision_mps;
    /**
     *  Target acceleration in longitidinal direction
     *  from perspective of the host vehicle at the
     *  predited collision point.
     *  Unit: m/s2
     */
    f32 abs_acceleration_x_collision_mps2;
    /**
     *  Driver brake support brake request
     *  associated with the target.
     *  Unit: m/s^2
     */
    f32 associated_dbs_brake_request_mps2;
    /**
     *  Associated ttc threshold for primary warning.
     *  Unit: ms
     */
    u16 primary_warn_ttc_thrs_ms;
    /**
     *  Associated ttc threshold for secondary warning.
     *  Unit: ms
     */
    u16 secondary_warn_ttc_thrs_ms;
    /**
     *  Associated ttc threshold for brake prefill.
     *  Unit: ms
     */
    u16 prefill_ttc_thrs_ms;
    /**
     *  Associated ttc threshold for partial brake.
     *  Unit: ms
     */
    u16 part_brake_ttc_thrs_ms;
    /**
     *  Associated ttc threshold for full brake.
     *  Unit: ms
     */
    u16 full_brake_ttc_thrs_ms;
    /**
     * Associated brake command.
     */
    enum EBPL_brake_command_type_E asscoiated_brake_command;
    /**
     * Associated warn command.
     */
    enum EBPL_warn_command_type_E asscoiated_warn_command;

#ifdef XEBPL_DBG_ENABLE
    si16 internal_dbs_brake_request_mps2;
    enum OBJC_dyn_obj_type_E classification;
    f32 safety_margin_m;
    u16 fcw1_ttc_incr_ms;
    u16 fcw2_ttc_incr_ms;
    u16 ttc_proc_delay_incr_ms;
    u16 decel_full_brake_cmps2;
#endif
    enum EBPL_ttc_calculation_method_E method;
    /**
     *  Indicates whether we would have a collision with this target if we stopped braking now.
     */
    bool_T has_collision_if_no_brake;
    bool_T is_crossing;
    /**
     * Target information valid flag.
     * True when structure data is correct, False if data is incorrect.
     *
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
};

#ifdef XEBPL_DBG_ENABLE
struct EBPL_command_daste_S
{
    enum EBPL_brake_command_type_E brake_commands[2];
    /* The 2 corresponds to the number of command filtering stages*/
    enum EBPL_warn_command_type_E warn_commands[2];
};
#endif

/**
 * \}
 */
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_AEB_TYPES_H */
