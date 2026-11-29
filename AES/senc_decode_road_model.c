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

/** \file senc_decode_road_model.c
 * \ingroup BDEC
 * \brief Auto Generated Header to decode struct CASP_road_model_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_decode_road_model.c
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

#include "senc_decode_road_model.h"



u32 SENC_DecodeRoadModel(struct CASP_road_model_S *data, const u8 bytebuffer[], u32 maxlength)
{
    struct CASP_tracked_boundary_S *data_tracked_boundarie;
    struct MTLI_cubic_polynomial_f32_S *data_boundarie_polynomial;
    struct MTLI_cubic_polynomial_f32_S *data_tra_boundarie_polynomial;
    struct CASP_curve_S *data_roa_eve_lis_hig_exgmgEKv6R;
    struct CASP_curve_S *data_roa_eve_lis_int_aheesClwu2;
    struct CASP_curve_S *data_roa_eve_list_curves_ahead;
    u32 bufferlength;
    u32 csize;
    si32 data_adj_lane_type_left;
    si32 data_adj_lane_type_right;
    si32 data_bou_func_lane_usability;
    struct CASP_boundary_S *data_boundarie;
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
    struct CASP_speed_limit_S *data_roa_eve_lis_hig_excg7KmaBL;
    si32 data_roa_eve_lis_hig_excpmL6UAo;
    si32 data_roa_eve_lis_hig_exes7LQkz1;
    si32 data_roa_eve_lis_hig_exgXSj36yg;
    si32 data_roa_eve_lis_hig_exhDOZ4K57;
    struct CASP_highway_exit_S *data_roa_eve_lis_hig_exit_ahead;
    si32 data_roa_eve_lis_int_ahcQdOVQfv;
    struct CASP_intersection_S *data_roa_eve_lis_int_ahead;
    si32 data_roa_seg_ego_lan_idx_acc;
    si32 data_roa_seg_segment_lane_type;
    si32 data_road_clas;
    struct CASP_road_event_list_S *data_road_event_list;
    struct CASP_road_segments_info_S *data_road_segment;
    struct CASP_road_segment_S *data_road_segment_segment;
    si32 data_road_type;
    si32 data_spe_lim_per_lan_spQaHm3o9X;
    si32 data_spe_lim_per_lan_spbRlWzJO8;
    si32 data_spe_lim_per_lan_spcuFBUczb;
    si32 data_spe_lim_per_lan_spgZm8bfxb;
    si32 data_spe_lim_per_lan_spgquZgJ7d;
    struct CASP_speed_limit_S *data_spe_lim_per_lan_sphHYAB1Em;
    si32 data_spe_lim_per_lan_sph_con;
    struct CASP_speed_limit_list_S *data_speed_limits_per_lane;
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
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_roa_eve_list_curves_ahead->curvature, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(u16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_roa_eve_list_curves_ahead->curve_start_m, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(u16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_roa_eve_list_curves_ahead->curve_end_m, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        }
    
        {
            data_roa_eve_lis_hig_exit_ahead = &data_road_event_list->highway_exit_ahead;
        
            {
                data_roa_eve_lis_hig_exgmgEKv6R = &data_roa_eve_lis_hig_exit_ahead->curve;
            
                csize = sizeof(f32);
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_roa_eve_lis_hig_exgmgEKv6R->curvature, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            
                csize = sizeof(u16);
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_roa_eve_lis_hig_exgmgEKv6R->curve_start_m, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            
                csize = sizeof(u16);
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_roa_eve_lis_hig_exgmgEKv6R->curve_end_m, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            }
        
            {
                data_roa_eve_lis_hig_excg7KmaBL = &data_roa_eve_lis_hig_exit_ahead->speed_limit_data;
            
                csize = sizeof(u32);
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_roa_eve_lis_hig_excg7KmaBL->offset_dist_start_cm, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            
                csize = sizeof(si16);
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_roa_eve_lis_hig_excg7KmaBL->y_dist_cm, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            
                csize = sizeof(u8);
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_roa_eve_lis_hig_excg7KmaBL->id, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            
                csize = sizeof(u8);
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_roa_eve_lis_hig_excg7KmaBL->speed_limit, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            
                csize = sizeof(si32);
                (void)memcpy(&data_roa_eve_lis_hig_exbDO9B0ot, &bytebuffer[bufferlength], csize);
                data_roa_eve_lis_hig_excg7KmaBL->speed_unit = (enum CASP_speed_unit_E)data_roa_eve_lis_hig_exbDO9B0ot;
                bufferlength += csize;
            
                csize = sizeof(si32);
                (void)memcpy(&data_roa_eve_lis_hig_exbjHa12d4, &bytebuffer[bufferlength], csize);
                data_roa_eve_lis_hig_excg7KmaBL->speed_limit_existence_conf = (enum CASP_traf_confidence_E)data_roa_eve_lis_hig_exbjHa12d4;
                bufferlength += csize;
            
                csize = sizeof(si32);
                (void)memcpy(&data_roa_eve_lis_hig_exgXSj36yg, &bytebuffer[bufferlength], csize);
                data_roa_eve_lis_hig_excg7KmaBL->sign_source = (enum CASP_traf_info_source_E)data_roa_eve_lis_hig_exgXSj36yg;
                bufferlength += csize;
            
                csize = sizeof(si32);
                (void)memcpy(&data_roa_eve_lis_hig_excpmL6UAo, &bytebuffer[bufferlength], csize);
                data_roa_eve_lis_hig_excg7KmaBL->vehicle_specific = (enum CASP_vehicle_specification_E)data_roa_eve_lis_hig_excpmL6UAo;
                bufferlength += csize;
            
                csize = sizeof(si32);
                (void)memcpy(&data_roa_eve_lis_hig_exhDOZ4K57, &bytebuffer[bufferlength], csize);
                data_roa_eve_lis_hig_excg7KmaBL->time_specific = (enum CASP_time_specifcation_E)data_roa_eve_lis_hig_exhDOZ4K57;
                bufferlength += csize;
            
                csize = sizeof(si32);
                (void)memcpy(&data_roa_eve_lis_hig_exc_con, &bytebuffer[bufferlength], csize);
                data_roa_eve_lis_hig_excg7KmaBL->condition = (enum CASP_condition_specifcation_E)data_roa_eve_lis_hig_exc_con;
                bufferlength += csize;
            }
        
            csize = sizeof(u16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_roa_eve_lis_hig_exit_ahead->exit_start_m, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            (void)memcpy(&data_roa_eve_lis_hig_exes7LQkz1, &bytebuffer[bufferlength], csize);
            data_roa_eve_lis_hig_exit_ahead->exit_direction = (enum CASP_highway_exit_direct_E)data_roa_eve_lis_hig_exes7LQkz1;
            bufferlength += csize;
        
            csize = sizeof(bool_T);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_roa_eve_lis_hig_exit_ahead->is_calculated_route, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        }
    
        {
            data_roa_eve_lis_int_ahead = &data_road_event_list->intersection_ahead;
        
            {
                data_roa_eve_lis_int_aheesClwu2 = &data_roa_eve_lis_int_ahead->roundabout_curve;
            
                csize = sizeof(f32);
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_roa_eve_lis_int_aheesClwu2->curvature, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            
                csize = sizeof(u16);
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_roa_eve_lis_int_aheesClwu2->curve_start_m, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            
                csize = sizeof(u16);
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_roa_eve_lis_int_aheesClwu2->curve_end_m, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            }
        
            csize = sizeof(u16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_roa_eve_lis_int_ahead->intersection_start_m, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            (void)memcpy(&data_roa_eve_lis_int_ahcQdOVQfv, &bytebuffer[bufferlength], csize);
            data_roa_eve_lis_int_ahead->intersection_ahead_type = (enum CASP_intersection_type_E)data_roa_eve_lis_int_ahcQdOVQfv;
            bufferlength += csize;
        }
    
        csize = sizeof(u32);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_road_event_list->timestamp_us, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_road_event_list->curve_count, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_road_event_list->update_count, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(bool_T);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_road_event_list->reset_flag, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(bool_T);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_road_event_list->valid, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    }

    for (i = 0U; (i < 8U) && (i < 8U); i++)
    {
        data_boundarie = &data->boundaries[i];
    
        {
            data_boundarie_polynomial = &data_boundarie->polynomial;
        
            csize = sizeof(f32);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_boundarie_polynomial->a, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_boundarie_polynomial->b, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_boundarie_polynomial->c, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_boundarie_polynomial->d, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        }
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_boundarie->detect_end_m, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_boundarie->detect_start_m, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_boundarie->existence_prob_pcnt, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_boundarie->unextended_detect_end_m, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_boundarie->line_width_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si32);
        (void)memcpy(&data_boundarie_color, &bytebuffer[bufferlength], csize);
        data_boundarie->color = (enum CASP_line_color_E)data_boundarie_color;
        bufferlength += csize;
    
        csize = sizeof(si32);
        (void)memcpy(&data_bou_func_lane_usability, &bytebuffer[bufferlength], csize);
        data_boundarie->func_lane_usability = (enum CASP_func_lane_usability_E)data_bou_func_lane_usability;
        bufferlength += csize;
    
        csize = sizeof(si32);
        (void)memcpy(&data_boundarie_origin, &bytebuffer[bufferlength], csize);
        data_boundarie->origin = (enum CASP_line_origin_E)data_boundarie_origin;
        bufferlength += csize;
    
        csize = sizeof(si32);
        (void)memcpy(&data_boundarie_position, &bytebuffer[bufferlength], csize);
        data_boundarie->position = (enum CASP_boundary_position_E)data_boundarie_position;
        bufferlength += csize;
    
        csize = sizeof(si32);
        (void)memcpy(&data_boundarie_quality, &bytebuffer[bufferlength], csize);
        data_boundarie->quality = (enum CASP_lane_quality_E)data_boundarie_quality;
        bufferlength += csize;
    
        csize = sizeof(si32);
        (void)memcpy(&data_boundarie_type, &bytebuffer[bufferlength], csize);
        data_boundarie->type = (enum CASP_boundary_type_E)data_boundarie_type;
        bufferlength += csize;
    }

    for (j = 0U; (j < 4U) && (j < 4U); j++)
    {
        data_tracked_boundarie = &data->tracked_boundaries[j];
    
        {
            data_tra_boundarie_polynomial = &data_tracked_boundarie->polynomial;
        
            csize = sizeof(f32);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_tra_boundarie_polynomial->a, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_tra_boundarie_polynomial->b, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_tra_boundarie_polynomial->c, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_tra_boundarie_polynomial->d, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        }
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_tracked_boundarie->start_m, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_tracked_boundarie->end_m, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    }

    for (k = 0U; (k < 5U) && (k < 5U); k++)
    {
        data_speed_limits_per_lane = &data->speed_limits_per_lane[k];
    
        for (l = 0U; (l < 3U) && (l < 3U); l++)
        {
            data_spe_lim_per_lan_sphHYAB1Em = &data_speed_limits_per_lane->speed_limit_list[l];
        
            csize = sizeof(u32);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_spe_lim_per_lan_sphHYAB1Em->offset_dist_start_cm, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(si16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_spe_lim_per_lan_sphHYAB1Em->y_dist_cm, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(u8);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_spe_lim_per_lan_sphHYAB1Em->id, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(u8);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_spe_lim_per_lan_sphHYAB1Em->speed_limit, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            (void)memcpy(&data_spe_lim_per_lan_spbRlWzJO8, &bytebuffer[bufferlength], csize);
            data_spe_lim_per_lan_sphHYAB1Em->speed_unit = (enum CASP_speed_unit_E)data_spe_lim_per_lan_spbRlWzJO8;
            bufferlength += csize;
        
            csize = sizeof(si32);
            (void)memcpy(&data_spe_lim_per_lan_spgquZgJ7d, &bytebuffer[bufferlength], csize);
            data_spe_lim_per_lan_sphHYAB1Em->speed_limit_existence_conf = (enum CASP_traf_confidence_E)data_spe_lim_per_lan_spgquZgJ7d;
            bufferlength += csize;
        
            csize = sizeof(si32);
            (void)memcpy(&data_spe_lim_per_lan_spgZm8bfxb, &bytebuffer[bufferlength], csize);
            data_spe_lim_per_lan_sphHYAB1Em->sign_source = (enum CASP_traf_info_source_E)data_spe_lim_per_lan_spgZm8bfxb;
            bufferlength += csize;
        
            csize = sizeof(si32);
            (void)memcpy(&data_spe_lim_per_lan_spQaHm3o9X, &bytebuffer[bufferlength], csize);
            data_spe_lim_per_lan_sphHYAB1Em->vehicle_specific = (enum CASP_vehicle_specification_E)data_spe_lim_per_lan_spQaHm3o9X;
            bufferlength += csize;
        
            csize = sizeof(si32);
            (void)memcpy(&data_spe_lim_per_lan_spcuFBUczb, &bytebuffer[bufferlength], csize);
            data_spe_lim_per_lan_sphHYAB1Em->time_specific = (enum CASP_time_specifcation_E)data_spe_lim_per_lan_spcuFBUczb;
            bufferlength += csize;
        
            csize = sizeof(si32);
            (void)memcpy(&data_spe_lim_per_lan_sph_con, &bytebuffer[bufferlength], csize);
            data_spe_lim_per_lan_sphHYAB1Em->condition = (enum CASP_condition_specifcation_E)data_spe_lim_per_lan_sph_con;
            bufferlength += csize;
        }
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_speed_limits_per_lane->num_speed_limits, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(bool_T);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_speed_limits_per_lane->valid, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    }

    {
        data_road_segment = &data->road_segments;
    
        for (l = 0U; (l < 3U) && (l < 3U); l++)
        {
            data_road_segment_segment = &data_road_segment->segments[l];
        
            csize = sizeof(u16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_road_segment_segment->dist_to_end_m, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(si32);
            for (m = 0U; (m < 6U) && (m < 6U); m++)
            {
        (void)memcpy(&data_roa_seg_segment_lane_type ,&bytebuffer[bufferlength], csize);
        data_road_segment_segment->lane_type[m] = (enum CASP_road_seg_lane_type_E)data_roa_seg_segment_lane_type;
        bufferlength += csize;
    }
        
            csize = sizeof(u8) * 6;
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_road_segment_segment->lane_id, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(bool_T) * 6;
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_road_segment_segment->lane_navi, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(u8);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_road_segment_segment->lane_num, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        }
    
        csize = sizeof(u16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_road_segment->ego_lane_len_m, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_road_segment->route_horizon_end_m, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_road_segment->last_seg_lane_navi_dist_m, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_road_segment->road_seg_num, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_road_segment->ego_lane_idx, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_road_segment->last_seg_lane_navi_idx, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_road_segment->last_seg_lane_navi_req_lc, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si32);
        (void)memcpy(&data_roa_seg_ego_lan_idx_acc, &bytebuffer[bufferlength], csize);
        data_road_segment->ego_lane_idx_accuracy = (enum CASP_lane_index_accuracy_E)data_roa_seg_ego_lan_idx_acc;
        bufferlength += csize;
    }

    csize = sizeof(u32);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->timestamp_us, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->stable_ego_lane_width_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->current_ego_lane_width_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->egolane_detect_range_m, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->unextended_detect_range_m, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->unext_det_range_med_quality_m, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->update_count, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->num_lanes_on_left_side, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->num_lanes_on_right_side, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_faster_lane_side, &bytebuffer[bufferlength], csize);
    data->faster_lane_side = (enum CASP_faster_lane_side_E)data_faster_lane_side;
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_driving_side, &bytebuffer[bufferlength], csize);
    data->driving_side = (enum CASP_side_E)data_driving_side;
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_adj_lane_type_left, &bytebuffer[bufferlength], csize);
    data->adj_lane_type_left = (enum CASP_adj_lane_type_E)data_adj_lane_type_left;
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_adj_lane_type_right, &bytebuffer[bufferlength], csize);
    data->adj_lane_type_right = (enum CASP_adj_lane_type_E)data_adj_lane_type_right;
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_host_lane_type, &bytebuffer[bufferlength], csize);
    data->host_lane_type = (enum CASP_host_lane_type_E)data_host_lane_type;
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_road_type, &bytebuffer[bufferlength], csize);
    data->road_type = (enum CASP_road_type_E)data_road_type;
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_road_clas, &bytebuffer[bufferlength], csize);
    data->road_class = (enum CASP_road_classification_E)data_road_clas;
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_on_highway_entry_ramp, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_ego_on_slow_lane, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_highway_entry, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_stable_ego_lane_width_expired, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->valid, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    return bufferlength;
}
