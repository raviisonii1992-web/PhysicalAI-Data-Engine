/* PRQA S 781 EOF */
/* << Both variables can clearly be distinguished. Compiler will throw an error if both are mixed. >> */
/* PRQA S 3450 EOF */
/* << The provision of the prototype of a function with internal linkage allows to define a function below a calling \
 *  function which may confuse the reviewer/developer.. >> */
/* PRQA S 3344 EOF */
/* << An explicit check for true/false a boolean variable is not needed. >> */
/******************************************************************************/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

/** \file objc_ext_objs.c
 *
 * Object detection interpolation module.
 *
 *
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> objc_ext_objs.c               </td></tr>
 * <tr> <td> Revision: </td> <td> 1.14.1.1.1.7                  </td></tr>
 * <tr> <td> Status:   </td> <td> ACCEPTED                  </td></tr>
 * <tr> <td> Author:   </td> <td> Julia Granitzka, OBJD </td></tr>
 * <tr> <td> Date:     </td> <td> 24-FEB-2015 16:55:06                </td></tr>
 * </table>
 *
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> XXXX                            </td></tr>
 * <tr> <td> TARGET:    </td> <td> <All/Freescale S12X/S12XE/...>  </td></tr>
 * </table>
 */

/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/
#include "dstdint.h"
#include "dstdbool.h"
#include "dstring.h"
#include "dassert.h"
#include "tmp_pdf.h"                             /* Project definitions       */

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "gl2dfloat.h"
#include "mtlifloat.h"
#include "mtlisiconv.h"
#include "objc_ipl.h"
#include "objc_veh.h"
#include "objc_ext_objs.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/

/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/

/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/

/******************************************************************************/
/*                      Definition of exported variables                      */
/******************************************************************************/

/******************************************************************************/
/*                    Definition of exported constant data                    */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

/*============================================================================*
 * Helper functions for transformation
 *============================================================================*/

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/
void OBJC_PredictAndEmcPedestrian(struct OBJC_dynamic_object_S* const p_pd,
                                  const struct GL2D_trafo_f32_S* const p_trafo,
                                  const f32 delta_time_sec)
{
     struct GL2D_frame_f32_S state;
     struct GL2D_frame_f32_S state_ego_comp;

     const f32 ang_rad = MTLI_ConvU16ToRad(p_pd->orientation_u16f);
     const f32 sin_ang = sinf(ang_rad);
     const f32 cos_ang = cosf(ang_rad);

     const f32 speed_mm_s = sqrtf((f32)((p_pd->abs_velocity_mm_s.x * p_pd->abs_velocity_mm_s.x) +
                                  (p_pd->abs_velocity_mm_s.y * p_pd->abs_velocity_mm_s.y)));

     const f32 speed_time = speed_mm_s * delta_time_sec;

     /* Prediction */
     state.p.x = (f32) p_pd->pos_mm.x + (speed_time * cos_ang);
     state.p.y = (f32) p_pd->pos_mm.y + (speed_time * sin_ang);
     /* No yaw rate for prediction */
     state.angle_rad = ang_rad;

     /* Ego motion compensation */
     state_ego_comp = GL2D_TrafoFrameF32(&state, p_trafo);

     p_pd->pos_mm.x = (si32) state_ego_comp.p.x;
     p_pd->pos_mm.y = (si32) state_ego_comp.p.y;
     p_pd->orientation_u16f = MTLI_ConvRadToU16(state_ego_comp.angle_rad);
}

 void OBJC_PredictAndEmcPedestrians(
     struct OBJC_pedestrians_S* const p_pedestrians,
     const struct CAPP_position32_S* const p_input_veh_pos,
     const u32 timestamp_2us)
 {
 XOBJD_DECISION_COVERAGE_CHECK_OFF
     /* Bullseye comment: No way to set this flag to false in MTF to can cover the false branch*/
     /* Prediction and ego-motion compensation */
     if (p_pedestrians->is_available)
 XOBJD_DECISION_COVERAGE_CHECK_ON
     {
         struct CAPP_position32_S veh_pos_meas;

         /* Get vehicle position at PD timestamp */
         bool_T rslt_valid = OBJC_VehGetVehiclePos(&veh_pos_meas, p_pedestrians->timestamp_2us);

         if (TRUE == rslt_valid)
         {
             const si32 delta_time_2us = MTLI_MinSignedDeltaU32(p_pedestrians->timestamp_2us, timestamp_2us);
             const f32 delta_time_sec = ((f32)delta_time_2us) * 0.000002f;
             struct GL2D_trafo_f32_S trafo;

             /* Get trafo from PD to current */
             OBJC_IplCalcTrafoF32Capp32(&veh_pos_meas, p_input_veh_pos, &trafo);

             for (u8 i = 0; i < p_pedestrians->buffer.num_pedestrians; i++)
             {
                 struct OBJC_dynamic_object_S* const p_pd = &p_pedestrians->buffer.pedestrians[i];

                 /* Is PD entry valid? */
                 if ((p_pd->track_id < (u8)OBJC_MAX_NUM_PEDESTRIANS) && (p_pd->type == OBJC_DYN_OBJ_PEDESTRIAN))
                 {
                     OBJC_PredictAndEmcPedestrian(p_pd, &trafo, delta_time_sec);
                 }
             }

             /* Update PD timestamp */
             p_pedestrians->timestamp_2us = timestamp_2us;
         }
         else
         {
             /* PD input could not be predicted - Mark as not available */
             p_pedestrians->is_available = FALSE;

             XOBJM_ERRT(FALSE, ERRT_HIGH);
         }
     }
 }

void OBJC_PredictAndEmcExtObject(struct OBJC_ext_dyn_object_S* const p_obj,
                                 const struct GL2D_trafo_f32_S* const p_trafo,
                                 const f32 delta_time_sec)
{
     struct GL2D_frame_f32_S state;
     struct GL2D_frame_f32_S state_ego_comp;

     const f32 ang_rad = MTLI_ConvDegToRad(p_obj->theta_deg);
     const f32 sin_ang = sinf(ang_rad);
     const f32 cos_ang = cosf(ang_rad);

     const f32 speed_time = p_obj->speed_mm_s * delta_time_sec;

     /* Prediction */
     state.p.x = p_obj->x_mm + (speed_time * cos_ang);
     state.p.y = p_obj->y_mm + (speed_time * sin_ang);
     state.angle_rad = ang_rad + (p_obj->yaw_rate_rad_s * delta_time_sec);

     /* Ego motion compensation */
     state_ego_comp = GL2D_TrafoFrameF32(&state, p_trafo);

     p_obj->x_mm = state_ego_comp.p.x;
     p_obj->y_mm = state_ego_comp.p.y;
     p_obj->theta_deg = MTLI_ConvRadToDeg(state_ego_comp.angle_rad);
}

void OBJC_PredictAndEmcExtObjects(struct OBJC_ext_dyn_objects_S* const p_ext_dyn_objects,
                                  const struct CAPP_position32_S* const p_input_veh_pos,
                                  const u32 timestamp_2us)
{
    /* Prediction and ego-motion compensation */
    if (p_ext_dyn_objects->is_available)
    {
        struct CAPP_position32_S veh_pos_meas;

        /* Get vehicle position at extended dynamic object timestamp */
        bool_T rslt_valid = OBJC_VehGetVehiclePos(&veh_pos_meas, p_ext_dyn_objects->timestamp_2us);

        if (FALSE != rslt_valid)
        {
            const si32 delta_time_2us = MTLI_MinSignedDeltaU32(p_ext_dyn_objects->timestamp_2us, timestamp_2us);
            const f32 delta_time_sec = (f32) delta_time_2us * 0.000002f;
            struct GL2D_trafo_f32_S trafo;

            /* Get trafo from extended dynamic object to current */
            OBJC_IplCalcTrafoF32Capp32(&veh_pos_meas, p_input_veh_pos, &trafo);

            for (u8 i = 0; i < p_ext_dyn_objects->buffer.num_objects; i++)
            {
                struct OBJC_ext_dyn_object_S* const p_obj = &p_ext_dyn_objects->buffer.objects[i];

                /* Is extended dynamic object entry valid? */
                if (TRUE == p_obj->valid)
                {
                    OBJC_PredictAndEmcExtObject(p_obj, &trafo, delta_time_sec);
                }
            }

            /* Update extended dynamic objects timestamp */
            p_ext_dyn_objects->timestamp_2us = timestamp_2us;
        }
        else
        {
            /* Extended dynamic object input could not be predicted - Mark as not available */
            p_ext_dyn_objects->is_available = FALSE;

            XOBJM_ERRT(FALSE, ERRT_HIGH);
        }
    }
}

