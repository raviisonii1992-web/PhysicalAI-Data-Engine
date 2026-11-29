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

/** \file senc_encode_road_model.c
 * \ingroup BDEC
 * \brief Auto Generated Header to encode struct CASP_road_model_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_encode_road_model.c
 * Architect: -
 * Owner:     -
 * User:      -
 * Date:      -
 *
 */

#include "dassert.h"
#include "dstdint.h"
#include "dstdbool.h"
#include "dstring.h"

#include "tmp_pdf.h"

#include "senc_encode_road_model.h"



u32 SENC_EncodeRoadModel(u8 bytebuffer[], u32 maxlength, const struct CASP_road_model_S *data)
{
    const struct CASP_tracked_boundary_S *data_tracked_boundarie;
    const struct MTLI_cubic_polynomial_f32_S *data_boundarie_polynomial;
    const struct MTLI_cubic_polynomial_f32_S *data_tra_boundarie_polynomial;
    const struct CASP_curve_S *data_roa_eve_lis_hig_exgmgEKv6R;
    const struct CASP_curve_S *data_roa_eve_lis_int_aheesClwu2;
    const struct CASP_curve_S *data_roa_eve_list_curves_ahead;
    u32 bufferlength;
    u32 csize;
    si32 data_adj_lane_type_left;
    si32 data_adj_lane_type_right;
    si32 data_bou_func_lane_usability;
    const struct CASP_boundary_S *data_boundarie;
    si32 data_boundarie_color;
    si32 data_boundarie_origin;
    si32 data_boundarie_position;
    si32 data_boundarie_quality;
    si32 data_boundarie_type;
    si32 data_driving_side;
    si32 data_faster_lane_side;
    si32 data_host_lane_type;
    si32 data_roa_eve_lis_hig_exbDO9B0ot;
    si32 data_roa_eve_lis_hig_exbjHa12d4;
    si32 data_roa_eve_lis_hig_exc_con;
    const struct CASP_speed_limit_S *data_roa_eve_lis_hig_excg7KmaBL;
    si32 data_roa_eve_lis_hig_excpmL6UAo;
    si32 data_roa_eve_lis_hig_exes7LQkz1;
    si32 data_roa_eve_lis_hig_exgXSj36yg;
    si32 data_roa_eve_lis_hig_exhDOZ4K57;
    const struct CASP_highway_exit_S *data_roa_eve_lis_hig_exit_ahead;
    si32 data_roa_eve_lis_int_ahcQdOVQfv;
    const struct CASP_intersection_S *data_roa_eve_lis_int_ahead;
    si32 data_roa_seg_ego_lan_idx_acc;
    si32 data_roa_seg_segment_lane_type;
    si32 data_road_clas;
    const struct CASP_road_event_list_S *data_road_event_list;
    const struct CASP_road_segments_info_S *data_road_segment;
    const struct CASP_road_segment_S *data_road_segment_segment;
    si32 data_road_type;
    si32 data_spe_lim_per_lan_spQaHm3o9X;
    si32 data_spe_lim_per_lan_spbRlWzJO8;
    si32 data_spe_lim_per_lan_spcuFBUczb;
    si32 data_spe_lim_per_lan_spgZm8bfxb;
    si32 data_spe_lim_per_lan_spgquZgJ7d;
    const struct CASP_speed_limit_S *data_spe_lim_per_lan_sphHYAB1Em;
    si32 data_spe_lim_per_lan_sph_con;
    const struct CASP_speed_limit_list_S *data_speed_limits_per_lane;
    u16 i;
    u16 j;
    u16 k;
    u16 l;
    u16 m;

    assert(sizeof(bool_T) == (1));
    assert(sizeof(f32) == (4));
    assert(sizeof(si16) == (2));
    assert(sizeof(si32) == (4));
    assert(sizeof(si8) == (1));
    assert(sizeof(u16) == (2));
    assert(sizeof(u32) == (4));
    assert(sizeof(u8) == (1));

    assert(maxlength >= (1225));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    {
        data_road_event_list = &data->road_event_list;
    
        for (i = 0U; (i < 6U) && (i < 6U); i++)
        {
            data_roa_eve_list_curves_ahead = &data_road_event_list->curves_ahead[i];
        
            csize = sizeof(f32);
            (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_list_curves_ahead->curvature, csize);
            bufferlength += csize;
        
            csize = sizeof(u16);
            (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_list_curves_ahead->curve_start_m, csize);
            bufferlength += csize;
        
            csize = sizeof(u16);
            (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_list_curves_ahead->curve_end_m, csize);
            bufferlength += csize;
        }
    
        {
            data_roa_eve_lis_hig_exit_ahead = &data_road_event_list->highway_exit_ahead;
        
            {
                data_roa_eve_lis_hig_exgmgEKv6R = &data_roa_eve_lis_hig_exit_ahead->curve;
            
                csize = sizeof(f32);
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_exgmgEKv6R->curvature, csize);
                bufferlength += csize;
            
                csize = sizeof(u16);
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_exgmgEKv6R->curve_start_m, csize);
                bufferlength += csize;
            
                csize = sizeof(u16);
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_exgmgEKv6R->curve_end_m, csize);
                bufferlength += csize;
            }
        
            {
                data_roa_eve_lis_hig_excg7KmaBL = &data_roa_eve_lis_hig_exit_ahead->speed_limit_data;
            
                csize = sizeof(u32);
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_excg7KmaBL->offset_dist_start_cm, csize);
                bufferlength += csize;
            
                csize = sizeof(si16);
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_excg7KmaBL->y_dist_cm, csize);
                bufferlength += csize;
            
                csize = sizeof(u8);
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_excg7KmaBL->id, csize);
                bufferlength += csize;
            
                csize = sizeof(u8);
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_excg7KmaBL->speed_limit, csize);
                bufferlength += csize;
            
                csize = sizeof(si32);
                data_roa_eve_lis_hig_exbDO9B0ot = (si32)data_roa_eve_lis_hig_excg7KmaBL->speed_unit;
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_exbDO9B0ot, csize);
                bufferlength += csize;
            
                csize = sizeof(si32);
                data_roa_eve_lis_hig_exbjHa12d4 = (si32)data_roa_eve_lis_hig_excg7KmaBL->speed_limit_existence_conf;
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_exbjHa12d4, csize);
                bufferlength += csize;
            
                csize = sizeof(si32);
                data_roa_eve_lis_hig_exgXSj36yg = (si32)data_roa_eve_lis_hig_excg7KmaBL->sign_source;
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_exgXSj36yg, csize);
                bufferlength += csize;
            
                csize = sizeof(si32);
                data_roa_eve_lis_hig_excpmL6UAo = (si32)data_roa_eve_lis_hig_excg7KmaBL->vehicle_specific;
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_excpmL6UAo, csize);
                bufferlength += csize;
            
                csize = sizeof(si32);
                data_roa_eve_lis_hig_exhDOZ4K57 = (si32)data_roa_eve_lis_hig_excg7KmaBL->time_specific;
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_exhDOZ4K57, csize);
                bufferlength += csize;
            
                csize = sizeof(si32);
                data_roa_eve_lis_hig_exc_con = (si32)data_roa_eve_lis_hig_excg7KmaBL->condition;
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_exc_con, csize);
                bufferlength += csize;
            }
        
            csize = sizeof(u16);
            (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_exit_ahead->exit_start_m, csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            data_roa_eve_lis_hig_exes7LQkz1 = (si32)data_roa_eve_lis_hig_exit_ahead->exit_direction;
            (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_exes7LQkz1, csize);
            bufferlength += csize;
        
            csize = sizeof(bool_T);
            (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_hig_exit_ahead->is_calculated_route, csize);
            bufferlength += csize;
        }
    
        {
            data_roa_eve_lis_int_ahead = &data_road_event_list->intersection_ahead;
        
            {
                data_roa_eve_lis_int_aheesClwu2 = &data_roa_eve_lis_int_ahead->roundabout_curve;
            
                csize = sizeof(f32);
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_int_aheesClwu2->curvature, csize);
                bufferlength += csize;
            
                csize = sizeof(u16);
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_int_aheesClwu2->curve_start_m, csize);
                bufferlength += csize;
            
                csize = sizeof(u16);
                (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_int_aheesClwu2->curve_end_m, csize);
                bufferlength += csize;
            }
        
            csize = sizeof(u16);
            (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_int_ahead->intersection_start_m, csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            data_roa_eve_lis_int_ahcQdOVQfv = (si32)data_roa_eve_lis_int_ahead->intersection_ahead_type;
            (void)memcpy(&bytebuffer[bufferlength], &data_roa_eve_lis_int_ahcQdOVQfv, csize);
            bufferlength += csize;
        }
    
        csize = sizeof(u32);
        (void)memcpy(&bytebuffer[bufferlength], &data_road_event_list->timestamp_us, csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_road_event_list->curve_count, csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_road_event_list->update_count, csize);
        bufferlength += csize;
    
        csize = sizeof(bool_T);
        (void)memcpy(&bytebuffer[bufferlength], &data_road_event_list->reset_flag, csize);
        bufferlength += csize;
    
        csize = sizeof(bool_T);
        (void)memcpy(&bytebuffer[bufferlength], &data_road_event_list->valid, csize);
        bufferlength += csize;
    }

    for (i = 0U; (i < 8U) && (i < 8U); i++)
    {
        data_boundarie = &data->boundaries[i];
    
        {
            data_boundarie_polynomial = &data_boundarie->polynomial;
        
            csize = sizeof(f32);
            (void)memcpy(&bytebuffer[bufferlength], &data_boundarie_polynomial->a, csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            (void)memcpy(&bytebuffer[bufferlength], &data_boundarie_polynomial->b, csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            (void)memcpy(&bytebuffer[bufferlength], &data_boundarie_polynomial->c, csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            (void)memcpy(&bytebuffer[bufferlength], &data_boundarie_polynomial->d, csize);
            bufferlength += csize;
        }
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_boundarie->detect_end_m, csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_boundarie->detect_start_m, csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_boundarie->existence_prob_pcnt, csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_boundarie->unextended_detect_end_m, csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_boundarie->line_width_cm, csize);
        bufferlength += csize;
    
        csize = sizeof(si32);
        data_boundarie_color = (si32)data_boundarie->color;
        (void)memcpy(&bytebuffer[bufferlength], &data_boundarie_color, csize);
        bufferlength += csize;
    
        csize = sizeof(si32);
        data_bou_func_lane_usability = (si32)data_boundarie->func_lane_usability;
        (void)memcpy(&bytebuffer[bufferlength], &data_bou_func_lane_usability, csize);
        bufferlength += csize;
    
        csize = sizeof(si32);
        data_boundarie_origin = (si32)data_boundarie->origin;
        (void)memcpy(&bytebuffer[bufferlength], &data_boundarie_origin, csize);
        bufferlength += csize;
    
        csize = sizeof(si32);
        data_boundarie_position = (si32)data_boundarie->position;
        (void)memcpy(&bytebuffer[bufferlength], &data_boundarie_position, csize);
        bufferlength += csize;
    
        csize = sizeof(si32);
        data_boundarie_quality = (si32)data_boundarie->quality;
        (void)memcpy(&bytebuffer[bufferlength], &data_boundarie_quality, csize);
        bufferlength += csize;
    
        csize = sizeof(si32);
        data_boundarie_type = (si32)data_boundarie->type;
        (void)memcpy(&bytebuffer[bufferlength], &data_boundarie_type, csize);
        bufferlength += csize;
    }

    for (j = 0U; (j < 4U) && (j < 4U); j++)
    {
        data_tracked_boundarie = &data->tracked_boundaries[j];
    
        {
            data_tra_boundarie_polynomial = &data_tracked_boundarie->polynomial;
        
            csize = sizeof(f32);
            (void)memcpy(&bytebuffer[bufferlength], &data_tra_boundarie_polynomial->a, csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            (void)memcpy(&bytebuffer[bufferlength], &data_tra_boundarie_polynomial->b, csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            (void)memcpy(&bytebuffer[bufferlength], &data_tra_boundarie_polynomial->c, csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            (void)memcpy(&bytebuffer[bufferlength], &data_tra_boundarie_polynomial->d, csize);
            bufferlength += csize;
        }
    
        csize = sizeof(si16);
        (void)memcpy(&bytebuffer[bufferlength], &data_tracked_boundarie->start_m, csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        (void)memcpy(&bytebuffer[bufferlength], &data_tracked_boundarie->end_m, csize);
        bufferlength += csize;
    }

    for (k = 0U; (k < 5U) && (k < 5U); k++)
    {
        data_speed_limits_per_lane = &data->speed_limits_per_lane[k];
    
        for (l = 0U; (l < 3U) && (l < 3U); l++)
        {
            data_spe_lim_per_lan_sphHYAB1Em = &data_speed_limits_per_lane->speed_limit_list[l];
        
            csize = sizeof(u32);
            (void)memcpy(&bytebuffer[bufferlength], &data_spe_lim_per_lan_sphHYAB1Em->offset_dist_start_cm, csize);
            bufferlength += csize;
        
            csize = sizeof(si16);
            (void)memcpy(&bytebuffer[bufferlength], &data_spe_lim_per_lan_sphHYAB1Em->y_dist_cm, csize);
            bufferlength += csize;
        
            csize = sizeof(u8);
            (void)memcpy(&bytebuffer[bufferlength], &data_spe_lim_per_lan_sphHYAB1Em->id, csize);
            bufferlength += csize;
        
            csize = sizeof(u8);
            (void)memcpy(&bytebuffer[bufferlength], &data_spe_lim_per_lan_sphHYAB1Em->speed_limit, csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            data_spe_lim_per_lan_spbRlWzJO8 = (si32)data_spe_lim_per_lan_sphHYAB1Em->speed_unit;
            (void)memcpy(&bytebuffer[bufferlength], &data_spe_lim_per_lan_spbRlWzJO8, csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            data_spe_lim_per_lan_spgquZgJ7d = (si32)data_spe_lim_per_lan_sphHYAB1Em->speed_limit_existence_conf;
            (void)memcpy(&bytebuffer[bufferlength], &data_spe_lim_per_lan_spgquZgJ7d, csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            data_spe_lim_per_lan_spgZm8bfxb = (si32)data_spe_lim_per_lan_sphHYAB1Em->sign_source;
            (void)memcpy(&bytebuffer[bufferlength], &data_spe_lim_per_lan_spgZm8bfxb, csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            data_spe_lim_per_lan_spQaHm3o9X = (si32)data_spe_lim_per_lan_sphHYAB1Em->vehicle_specific;
            (void)memcpy(&bytebuffer[bufferlength], &data_spe_lim_per_lan_spQaHm3o9X, csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            data_spe_lim_per_lan_spcuFBUczb = (si32)data_spe_lim_per_lan_sphHYAB1Em->time_specific;
            (void)memcpy(&bytebuffer[bufferlength], &data_spe_lim_per_lan_spcuFBUczb, csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            data_spe_lim_per_lan_sph_con = (si32)data_spe_lim_per_lan_sphHYAB1Em->condition;
            (void)memcpy(&bytebuffer[bufferlength], &data_spe_lim_per_lan_sph_con, csize);
            bufferlength += csize;
        }
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_speed_limits_per_lane->num_speed_limits, csize);
        bufferlength += csize;
    
        csize = sizeof(bool_T);
        (void)memcpy(&bytebuffer[bufferlength], &data_speed_limits_per_lane->valid, csize);
        bufferlength += csize;
    }

    {
        data_road_segment = &data->road_segments;
    
        for (l = 0U; (l < 3U) && (l < 3U); l++)
        {
            data_road_segment_segment = &data_road_segment->segments[l];
        
            csize = sizeof(u16);
            (void)memcpy(&bytebuffer[bufferlength], &data_road_segment_segment->dist_to_end_m, csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            for (m = 0U; (m < 6U) && (m < 6U); m++)
            {
        data_roa_seg_segment_lane_type = (si32)data_road_segment_segment->lane_type[m];
        (void)memcpy(&bytebuffer[bufferlength], &data_roa_seg_segment_lane_type, csize);
        bufferlength += csize;
    }
        
            csize = sizeof(u8) * 6;
            (void)memcpy(&bytebuffer[bufferlength], &data_road_segment_segment->lane_id, csize);
            bufferlength += csize;
        
            csize = sizeof(bool_T) * 6;
            (void)memcpy(&bytebuffer[bufferlength], &data_road_segment_segment->lane_navi, csize);
            bufferlength += csize;
        
            csize = sizeof(u8);
            (void)memcpy(&bytebuffer[bufferlength], &data_road_segment_segment->lane_num, csize);
            bufferlength += csize;
        }
    
        csize = sizeof(u16);
        (void)memcpy(&bytebuffer[bufferlength], &data_road_segment->ego_lane_len_m, csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        (void)memcpy(&bytebuffer[bufferlength], &data_road_segment->route_horizon_end_m, csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        (void)memcpy(&bytebuffer[bufferlength], &data_road_segment->last_seg_lane_navi_dist_m, csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_road_segment->road_seg_num, csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_road_segment->ego_lane_idx, csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_road_segment->last_seg_lane_navi_idx, csize);
        bufferlength += csize;
    
        csize = sizeof(si8);
        (void)memcpy(&bytebuffer[bufferlength], &data_road_segment->last_seg_lane_navi_req_lc, csize);
        bufferlength += csize;
    
        csize = sizeof(si32);
        data_roa_seg_ego_lan_idx_acc = (si32)data_road_segment->ego_lane_idx_accuracy;
        (void)memcpy(&bytebuffer[bufferlength], &data_roa_seg_ego_lan_idx_acc, csize);
        bufferlength += csize;
    }

    csize = sizeof(u32);
    (void)memcpy(&bytebuffer[bufferlength], &data->timestamp_us, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->stable_ego_lane_width_cm, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->current_ego_lane_width_cm, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->egolane_detect_range_m, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->unextended_detect_range_m, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->unext_det_range_med_quality_m, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->update_count, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->num_lanes_on_left_side, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->num_lanes_on_right_side, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_faster_lane_side = (si32)data->faster_lane_side;
    (void)memcpy(&bytebuffer[bufferlength], &data_faster_lane_side, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_driving_side = (si32)data->driving_side;
    (void)memcpy(&bytebuffer[bufferlength], &data_driving_side, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_adj_lane_type_left = (si32)data->adj_lane_type_left;
    (void)memcpy(&bytebuffer[bufferlength], &data_adj_lane_type_left, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_adj_lane_type_right = (si32)data->adj_lane_type_right;
    (void)memcpy(&bytebuffer[bufferlength], &data_adj_lane_type_right, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_host_lane_type = (si32)data->host_lane_type;
    (void)memcpy(&bytebuffer[bufferlength], &data_host_lane_type, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_road_type = (si32)data->road_type;
    (void)memcpy(&bytebuffer[bufferlength], &data_road_type, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_road_clas = (si32)data->road_class;
    (void)memcpy(&bytebuffer[bufferlength], &data_road_clas, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_on_highway_entry_ramp, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_ego_on_slow_lane, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_highway_entry, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_stable_ego_lane_width_expired, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->valid, csize);
    bufferlength += csize;

    return bufferlength;
}
