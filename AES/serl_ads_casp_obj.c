#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_obj.h"

/* Adding dependent serializer headers */
#include "serl_ads_casp_ext.h"
#include "serl_ads_casp_lne.h"


void SA_Dec_struct_CASP_accel_with_covar_matrix_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accel_with_covar_matrix_S* const p_value)
{
    SA_Dec_struct_CASP_covar_matrix_S(p, p_pos, &p_value->covar);
    p_value->x_cmps2 = Decode_si16(p, p_pos);
    p_value->y_cmps2 = Decode_si16(p, p_pos);
}

void SA_Enc_struct_CASP_accel_with_covar_matrix_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accel_with_covar_matrix_S* const p_value)
{
    SA_Enc_struct_CASP_covar_matrix_S(p, p_pos, &p_value->covar);
    Encode_si16(p, p_pos, p_value->x_cmps2);
    Encode_si16(p, p_pos, p_value->y_cmps2);
}

void SA_Dec_struct_CASP_box_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_box_S* const p_value)
{
    SA_Dec_struct_CASP_pos_with_covar_matrix_S(p, p_pos, &p_value->pos_with_covar_matrix);
    p_value->orientation_mrad = Decode_si16(p, p_pos);
    p_value->length_cm = Decode_u16(p, p_pos);
    p_value->length_uncer = Decode_u16(p, p_pos);
    p_value->orientation_uncer = Decode_u16(p, p_pos);
    p_value->width_cm = Decode_u16(p, p_pos);
    p_value->width_uncer = Decode_u16(p, p_pos);
    p_value->reference_point_type = SA_Dec_enum_CASP_reference_point_type_E(p, p_pos);
}

void SA_Enc_struct_CASP_box_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_box_S* const p_value)
{
    SA_Enc_struct_CASP_pos_with_covar_matrix_S(p, p_pos, &p_value->pos_with_covar_matrix);
    Encode_si16(p, p_pos, p_value->orientation_mrad);
    Encode_u16(p, p_pos, p_value->length_cm);
    Encode_u16(p, p_pos, p_value->length_uncer);
    Encode_u16(p, p_pos, p_value->orientation_uncer);
    Encode_u16(p, p_pos, p_value->width_cm);
    Encode_u16(p, p_pos, p_value->width_uncer);
    SA_Enc_enum_CASP_reference_point_type_E(p, p_pos, p_value->reference_point_type);
}

void SA_Dec_struct_CASP_ca_obj_enrichment_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_ca_obj_enrichment_S* const p_value)
{
    SA_Dec_struct_CASP_pos_S(p, p_pos, &p_value->ca_pos);
    p_value->time_to_collision_s = Decode_f32(p, p_pos);
    p_value->dist_to_ego_lane_left_line_cm = Decode_si16(p, p_pos);
    p_value->dist_to_ego_lane_right_line_cm = Decode_si16(p, p_pos);
    p_value->distance_to_ego_path_cm = Decode_si16(p, p_pos);
    p_value->height_cm = Decode_u16(p, p_pos);
    p_value->width_cm = Decode_u16(p, p_pos);
    p_value->id = Decode_u8(p, p_pos);
    p_value->ca_obj_type = SA_Dec_enum_CASP_cnstr_area_obj_type_E(p, p_pos);
    p_value->ego_path_assignment = SA_Dec_enum_CASP_lane_id_E(p, p_pos);
    p_value->lane_assignment = SA_Dec_enum_CASP_lane_id_E(p, p_pos);
    p_value->is_inside_roi = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_ca_obj_enrichment_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_ca_obj_enrichment_S* const p_value)
{
    SA_Enc_struct_CASP_pos_S(p, p_pos, &p_value->ca_pos);
    Encode_f32(p, p_pos, p_value->time_to_collision_s);
    Encode_si16(p, p_pos, p_value->dist_to_ego_lane_left_line_cm);
    Encode_si16(p, p_pos, p_value->dist_to_ego_lane_right_line_cm);
    Encode_si16(p, p_pos, p_value->distance_to_ego_path_cm);
    Encode_u16(p, p_pos, p_value->height_cm);
    Encode_u16(p, p_pos, p_value->width_cm);
    Encode_u8(p, p_pos, p_value->id);
    SA_Enc_enum_CASP_cnstr_area_obj_type_E(p, p_pos, p_value->ca_obj_type);
    SA_Enc_enum_CASP_lane_id_E(p, p_pos, p_value->ego_path_assignment);
    SA_Enc_enum_CASP_lane_id_E(p, p_pos, p_value->lane_assignment);
    Encode_bool_T(p, p_pos, p_value->is_inside_roi);
}

void SA_Dec_struct_CASP_classification_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_classification_info_S* const p_value)
{
    p_value->classification_age_ms = Decode_u16(p, p_pos);
    p_value->conf_pcnt = Decode_u8(p, p_pos);
    p_value->classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
}

void SA_Enc_struct_CASP_classification_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_classification_info_S* const p_value)
{
    Encode_u16(p, p_pos, p_value->classification_age_ms);
    Encode_u8(p, p_pos, p_value->conf_pcnt);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->classification);
}

enum CASP_cnstr_area_meas_status_E SA_Dec_enum_CASP_cnstr_area_meas_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_cnstr_area_meas_status_E value;
    
    value = (enum CASP_cnstr_area_meas_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_cnstr_area_meas_status_E(u8* const p, u32* const p_pos, const enum CASP_cnstr_area_meas_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_cnstr_area_obj_type_E SA_Dec_enum_CASP_cnstr_area_obj_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_cnstr_area_obj_type_E value;
    
    value = (enum CASP_cnstr_area_obj_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_cnstr_area_obj_type_E(u8* const p, u32* const p_pos, const enum CASP_cnstr_area_obj_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_cnstr_area_object_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_cnstr_area_object_S* const p_value)
{
    p_value->x_cm = Decode_si16(p, p_pos);
    p_value->y_cm = Decode_si16(p, p_pos);
    p_value->x_std_dev_cm = Decode_u16(p, p_pos);
    p_value->y_std_dev_cm = Decode_u16(p, p_pos);
    p_value->rel_height_cm = Decode_si16(p, p_pos);
    p_value->rel_height_std_dev_cm = Decode_u16(p, p_pos);
    p_value->width_cm = Decode_u16(p, p_pos);
    p_value->width_std_dev_cm = Decode_u16(p, p_pos);
    p_value->height_cm = Decode_u16(p, p_pos);
    p_value->height_std_dev_cm = Decode_u16(p, p_pos);
    p_value->id = Decode_u8(p, p_pos);
    p_value->cam_frame_age = Decode_u8(p, p_pos);
    p_value->type = SA_Dec_enum_CASP_cnstr_area_obj_type_E(p, p_pos);
    p_value->exist_prob_percent = Decode_u8(p, p_pos);
    p_value->meas_status = SA_Dec_enum_CASP_cnstr_area_meas_status_E(p, p_pos);
    p_value->class_onfidence = Decode_u8(p, p_pos);
}

void SA_Enc_struct_CASP_cnstr_area_object_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_cnstr_area_object_S* const p_value)
{
    Encode_si16(p, p_pos, p_value->x_cm);
    Encode_si16(p, p_pos, p_value->y_cm);
    Encode_u16(p, p_pos, p_value->x_std_dev_cm);
    Encode_u16(p, p_pos, p_value->y_std_dev_cm);
    Encode_si16(p, p_pos, p_value->rel_height_cm);
    Encode_u16(p, p_pos, p_value->rel_height_std_dev_cm);
    Encode_u16(p, p_pos, p_value->width_cm);
    Encode_u16(p, p_pos, p_value->width_std_dev_cm);
    Encode_u16(p, p_pos, p_value->height_cm);
    Encode_u16(p, p_pos, p_value->height_std_dev_cm);
    Encode_u8(p, p_pos, p_value->id);
    Encode_u8(p, p_pos, p_value->cam_frame_age);
    SA_Enc_enum_CASP_cnstr_area_obj_type_E(p, p_pos, p_value->type);
    Encode_u8(p, p_pos, p_value->exist_prob_percent);
    SA_Enc_enum_CASP_cnstr_area_meas_status_E(p, p_pos, p_value->meas_status);
    Encode_u8(p, p_pos, p_value->class_onfidence);
}

void SA_Dec_struct_CASP_covar_matrix_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_covar_matrix_S* const p_value)
{
    p_value->xy_covar = Decode_si32(p, p_pos);
    p_value->x_variance = Decode_u32(p, p_pos);
    p_value->y_variance = Decode_u32(p, p_pos);
}

void SA_Enc_struct_CASP_covar_matrix_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_covar_matrix_S* const p_value)
{
    Encode_si32(p, p_pos, p_value->xy_covar);
    Encode_u32(p, p_pos, p_value->x_variance);
    Encode_u32(p, p_pos, p_value->y_variance);
}

void SA_Dec_struct_CASP_dyn_obj_enrichment_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_dyn_obj_enrichment_S* const p_value)
{
    SA_Dec_struct_CASP_pos_S(p, p_pos, &p_value->rear_center_point);
    p_value->time_to_collision_s = Decode_f32(p, p_pos);
    p_value->angle_orientation_ego_path_ddeg = Decode_si16(p, p_pos);
    p_value->angle_speedvector_ego_path_ddeg = Decode_si16(p, p_pos);
    p_value->dist_to_ego_lane_left_line_cm = Decode_si16(p, p_pos);
    p_value->dist_to_ego_lane_right_line_cm = Decode_si16(p, p_pos);
    p_value->distance_to_ego_lane_cm = Decode_si16(p, p_pos);
    p_value->distance_to_ego_path_cm = Decode_si16(p, p_pos);
    p_value->abs_speed_cmps = Decode_si16(p, p_pos);
    p_value->rel_speed_cmps = Decode_si16(p, p_pos);
    p_value->id = Decode_u8(p, p_pos);
    p_value->lane_assignment = SA_Dec_enum_CASP_lane_id_E(p, p_pos);
    p_value->ego_path_assignment = SA_Dec_enum_CASP_lane_id_E(p, p_pos);
    p_value->adv_lane_assignment = SA_Dec_enum_CASP_adv_lane_id_E(p, p_pos);
    p_value->status = SA_Dec_enum_CASP_lane_status_E(p, p_pos);
    p_value->blinker_direction = SA_Dec_enum_CASP_blinker_info_E(p, p_pos);
    p_value->is_oncoming = Decode_bool_T(p, p_pos);
    p_value->is_oncoming_lateral = Decode_bool_T(p, p_pos);
    p_value->is_inside_roi = Decode_bool_T(p, p_pos);
    p_value->is_me_lane_assigned = Decode_bool_T(p, p_pos);
    p_value->is_brake_light_on = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_dyn_obj_enrichment_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_dyn_obj_enrichment_S* const p_value)
{
    SA_Enc_struct_CASP_pos_S(p, p_pos, &p_value->rear_center_point);
    Encode_f32(p, p_pos, p_value->time_to_collision_s);
    Encode_si16(p, p_pos, p_value->angle_orientation_ego_path_ddeg);
    Encode_si16(p, p_pos, p_value->angle_speedvector_ego_path_ddeg);
    Encode_si16(p, p_pos, p_value->dist_to_ego_lane_left_line_cm);
    Encode_si16(p, p_pos, p_value->dist_to_ego_lane_right_line_cm);
    Encode_si16(p, p_pos, p_value->distance_to_ego_lane_cm);
    Encode_si16(p, p_pos, p_value->distance_to_ego_path_cm);
    Encode_si16(p, p_pos, p_value->abs_speed_cmps);
    Encode_si16(p, p_pos, p_value->rel_speed_cmps);
    Encode_u8(p, p_pos, p_value->id);
    SA_Enc_enum_CASP_lane_id_E(p, p_pos, p_value->lane_assignment);
    SA_Enc_enum_CASP_lane_id_E(p, p_pos, p_value->ego_path_assignment);
    SA_Enc_enum_CASP_adv_lane_id_E(p, p_pos, p_value->adv_lane_assignment);
    SA_Enc_enum_CASP_lane_status_E(p, p_pos, p_value->status);
    SA_Enc_enum_CASP_blinker_info_E(p, p_pos, p_value->blinker_direction);
    Encode_bool_T(p, p_pos, p_value->is_oncoming);
    Encode_bool_T(p, p_pos, p_value->is_oncoming_lateral);
    Encode_bool_T(p, p_pos, p_value->is_inside_roi);
    Encode_bool_T(p, p_pos, p_value->is_me_lane_assigned);
    Encode_bool_T(p, p_pos, p_value->is_brake_light_on);
}

void SA_Dec_struct_CASP_dyn_obj_enrichment_list_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_dyn_obj_enrichment_list_S* const p_value)
{
    u16 i_dim1;

    p_value->num_object_enrichment = Decode_u8(p, p_pos);
    p_value->max_num_object_enrichment = Decode_u8(p, p_pos);

    if (p_value->max_num_object_enrichment > (sizeof(p_value->object_enrichment) / sizeof(p_value->object_enrichment[0])))
    {
        _ASSERT(FALSE);
    }

    if (p_value->num_object_enrichment > p_value->max_num_object_enrichment)
    {
        _ASSERT(FALSE);
    }

    for(i_dim1=0;i_dim1<(u16)p_value->max_num_object_enrichment;++i_dim1)
    {
        SA_Dec_struct_CASP_dyn_obj_enrichment_S(p, p_pos, &p_value->object_enrichment[i_dim1]);
    }
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->cipv_id = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_dyn_obj_enrichment_list_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_dyn_obj_enrichment_list_S* const p_value)
{
    u16 i_dim1;

    Encode_u8(p, p_pos, p_value->num_object_enrichment);
    Encode_u8(p, p_pos, p_value->max_num_object_enrichment);

    if (p_value->max_num_object_enrichment > (sizeof(p_value->object_enrichment) / sizeof(p_value->object_enrichment[0])))
    {
        _ASSERT(FALSE);
    }

    if (p_value->num_object_enrichment > p_value->max_num_object_enrichment)
    {
        _ASSERT(FALSE);
    }

    for(i_dim1=0;i_dim1<(u16)p_value->max_num_object_enrichment;++i_dim1)
    {
        SA_Enc_struct_CASP_dyn_obj_enrichment_S(p, p_pos, &p_value->object_enrichment[i_dim1]);
    }
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->cipv_id);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_dynamic_object_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_dynamic_object_S* const p_value)
{
    u16 i_dim1;

    SA_Dec_struct_CASP_accel_with_covar_matrix_S(p, p_pos, &p_value->accel_with_covar_matrix);
    SA_Dec_struct_CASP_box_S(p, p_pos, &p_value->box);
    SA_Dec_struct_CASP_classification_info_S(p, p_pos, &p_value->classification_info);
    SA_Dec_struct_CASP_track_S(p, p_pos, &p_value->track);
    SA_Dec_struct_CASP_vel_with_covar_matrix_S(p, p_pos, &p_value->vel_with_covar_matrix);
    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        p_value->extended_data_index[i_dim1] = Decode_u16(p, p_pos);
    }
    p_value->motion_type = SA_Dec_enum_CASP_motion_type_E(p, p_pos);
}

void SA_Enc_struct_CASP_dynamic_object_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_dynamic_object_S* const p_value)
{
    u16 i_dim1;

    SA_Enc_struct_CASP_accel_with_covar_matrix_S(p, p_pos, &p_value->accel_with_covar_matrix);
    SA_Enc_struct_CASP_box_S(p, p_pos, &p_value->box);
    SA_Enc_struct_CASP_classification_info_S(p, p_pos, &p_value->classification_info);
    SA_Enc_struct_CASP_track_S(p, p_pos, &p_value->track);
    SA_Enc_struct_CASP_vel_with_covar_matrix_S(p, p_pos, &p_value->vel_with_covar_matrix);
    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        Encode_u16(p, p_pos, p_value->extended_data_index[i_dim1]);
    }
    SA_Enc_enum_CASP_motion_type_E(p, p_pos, p_value->motion_type);
}

void SA_Dec_struct_CASP_fcam_cnstr_area_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_fcam_cnstr_area_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Dec_struct_CASP_cnstr_area_object_S(p, p_pos, &p_value->objects[i_dim1]);
    }
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->num_objects = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_fcam_cnstr_area_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_fcam_cnstr_area_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Enc_struct_CASP_cnstr_area_object_S(p, p_pos, &p_value->objects[i_dim1]);
    }
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->num_objects);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_field_of_view_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_field_of_view_S* const p_value)
{
    SA_Dec_struct_CASP_pos_S(p, p_pos, &p_value->pos_cm);
    p_value->end_angle_mrad = Decode_si16(p, p_pos);
    p_value->start_angle_mrad = Decode_si16(p, p_pos);
    p_value->detect_range_end_cm = Decode_u16(p, p_pos);
    p_value->detect_range_start_cm = Decode_u16(p, p_pos);
}

void SA_Enc_struct_CASP_field_of_view_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_field_of_view_S* const p_value)
{
    SA_Enc_struct_CASP_pos_S(p, p_pos, &p_value->pos_cm);
    Encode_si16(p, p_pos, p_value->end_angle_mrad);
    Encode_si16(p, p_pos, p_value->start_angle_mrad);
    Encode_u16(p, p_pos, p_value->detect_range_end_cm);
    Encode_u16(p, p_pos, p_value->detect_range_start_cm);
}

void SA_Dec_struct_CASP_gen_dynamic_object_list_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_gen_dynamic_object_list_S* const p_value)
{
    u16 i_dim1;

    p_value->num_objects = Decode_u8(p, p_pos);
    p_value->max_num_objects = Decode_u8(p, p_pos);

    if (p_value->max_num_objects > (sizeof(p_value->objects) / sizeof(p_value->objects[0])))
    {
        _ASSERT(FALSE);
    }

    if (p_value->num_objects > p_value->max_num_objects)
    {
        _ASSERT(FALSE);
    }

    for(i_dim1=0;i_dim1<(u16)p_value->max_num_objects;++i_dim1)
    {
        SA_Dec_struct_CASP_dynamic_object_S(p, p_pos, &p_value->objects[i_dim1]);
    }
    SA_Dec_struct_CASP_field_of_view_S(p, p_pos, &p_value->field_of_view);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_gen_dynamic_object_list_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_gen_dynamic_object_list_S* const p_value)
{
    u16 i_dim1;

    Encode_u8(p, p_pos, p_value->num_objects);
    Encode_u8(p, p_pos, p_value->max_num_objects);

    if (p_value->max_num_objects > (sizeof(p_value->objects) / sizeof(p_value->objects[0])))
    {
        _ASSERT(FALSE);
    }

    if (p_value->num_objects > p_value->max_num_objects)
    {
        _ASSERT(FALSE);
    }

    for(i_dim1=0;i_dim1<(u16)p_value->max_num_objects;++i_dim1)
    {
        SA_Enc_struct_CASP_dynamic_object_S(p, p_pos, &p_value->objects[i_dim1]);
    }
    SA_Enc_struct_CASP_field_of_view_S(p, p_pos, &p_value->field_of_view);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_lane_status_E SA_Dec_enum_CASP_lane_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lane_status_E value;
    
    value = (enum CASP_lane_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lane_status_E(u8* const p, u32* const p_pos, const enum CASP_lane_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_motion_type_E SA_Dec_enum_CASP_motion_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_motion_type_E value;
    
    value = (enum CASP_motion_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_motion_type_E(u8* const p, u32* const p_pos, const enum CASP_motion_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_pos_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_pos_S* const p_value)
{
    p_value->x_cm = Decode_si16(p, p_pos);
    p_value->y_cm = Decode_si16(p, p_pos);
}

void SA_Enc_struct_CASP_pos_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_pos_S* const p_value)
{
    Encode_si16(p, p_pos, p_value->x_cm);
    Encode_si16(p, p_pos, p_value->y_cm);
}

void SA_Dec_struct_CASP_pos_with_covar_matrix_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_pos_with_covar_matrix_S* const p_value)
{
    SA_Dec_struct_CASP_covar_matrix_S(p, p_pos, &p_value->covar);
    p_value->x_cm = Decode_si16(p, p_pos);
    p_value->y_cm = Decode_si16(p, p_pos);
}

void SA_Enc_struct_CASP_pos_with_covar_matrix_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_pos_with_covar_matrix_S* const p_value)
{
    SA_Enc_struct_CASP_covar_matrix_S(p, p_pos, &p_value->covar);
    Encode_si16(p, p_pos, p_value->x_cm);
    Encode_si16(p, p_pos, p_value->y_cm);
}

enum CASP_reference_point_type_E SA_Dec_enum_CASP_reference_point_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_reference_point_type_E value;
    
    value = (enum CASP_reference_point_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_reference_point_type_E(u8* const p, u32* const p_pos, const enum CASP_reference_point_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_track_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_track_S* const p_value)
{
    p_value->object_age_ms = Decode_u16(p, p_pos);
    p_value->prediction_age_ms = Decode_u16(p, p_pos);
    p_value->id = Decode_u8(p, p_pos);
    p_value->existence_prob_pcnt = Decode_u8(p, p_pos);
    p_value->num_detected_sensor_type = Decode_u8(p, p_pos);
    p_value->dead_prob_fca_pcnt = Decode_u8(p, p_pos);
    p_value->dead_prob_rad_pcnt = Decode_u8(p, p_pos);
}

void SA_Enc_struct_CASP_track_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_track_S* const p_value)
{
    Encode_u16(p, p_pos, p_value->object_age_ms);
    Encode_u16(p, p_pos, p_value->prediction_age_ms);
    Encode_u8(p, p_pos, p_value->id);
    Encode_u8(p, p_pos, p_value->existence_prob_pcnt);
    Encode_u8(p, p_pos, p_value->num_detected_sensor_type);
    Encode_u8(p, p_pos, p_value->dead_prob_fca_pcnt);
    Encode_u8(p, p_pos, p_value->dead_prob_rad_pcnt);
}

void SA_Dec_struct_CASP_vel_with_covar_matrix_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_vel_with_covar_matrix_S* const p_value)
{
    SA_Dec_struct_CASP_covar_matrix_S(p, p_pos, &p_value->covar);
    p_value->abs_x_cmps = Decode_si16(p, p_pos);
    p_value->abs_y_cmps = Decode_si16(p, p_pos);
    p_value->rel_x_cmps = Decode_si16(p, p_pos);
    p_value->rel_y_cmps = Decode_si16(p, p_pos);
}

void SA_Enc_struct_CASP_vel_with_covar_matrix_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_vel_with_covar_matrix_S* const p_value)
{
    SA_Enc_struct_CASP_covar_matrix_S(p, p_pos, &p_value->covar);
    Encode_si16(p, p_pos, p_value->abs_x_cmps);
    Encode_si16(p, p_pos, p_value->abs_y_cmps);
    Encode_si16(p, p_pos, p_value->rel_x_cmps);
    Encode_si16(p, p_pos, p_value->rel_y_cmps);
}


/* Encode function for CASP_dyn_obj_enrichment_list_S */
u32 SERL_ADS_EncodeStruct_CASP_dyn_obj_enrichment_list_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_dyn_obj_enrichment_list_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_DYN_OBJ_ENRICHMENT_LIST_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_DYN_OBJ_ENRICHMENT_LIST_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_DYN_OBJ_ENRICHMENT_LIST_S.version );
        if(SERL_ADS_CASP_DYN_OBJ_ENRICHMENT_LIST_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_dyn_obj_enrichment_list_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_DYN_OBJ_ENRICHMENT_LIST_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_DYN_OBJ_ENRICHMENT_LIST_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_dyn_obj_enrichment_list_S */
u32 SERL_ADS_DecodeStruct_CASP_dyn_obj_enrichment_list_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_dyn_obj_enrichment_list_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_DYN_OBJ_ENRICHMENT_LIST_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_dyn_obj_enrichment_list_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_gen_dynamic_object_list_S */
u32 SERL_ADS_EncodeStruct_CASP_gen_dynamic_object_list_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_gen_dynamic_object_list_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_GEN_DYNAMIC_OBJECT_LIST_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_GEN_DYNAMIC_OBJECT_LIST_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_GEN_DYNAMIC_OBJECT_LIST_S.version );
        if(SERL_ADS_CASP_GEN_DYNAMIC_OBJECT_LIST_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_gen_dynamic_object_list_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_GEN_DYNAMIC_OBJECT_LIST_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_GEN_DYNAMIC_OBJECT_LIST_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_gen_dynamic_object_list_S */
u32 SERL_ADS_DecodeStruct_CASP_gen_dynamic_object_list_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_gen_dynamic_object_list_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_GEN_DYNAMIC_OBJECT_LIST_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_gen_dynamic_object_list_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_fcam_cnstr_area_S */
u32 SERL_ADS_EncodeStruct_CASP_fcam_cnstr_area_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_fcam_cnstr_area_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_FCAM_CNSTR_AREA_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_FCAM_CNSTR_AREA_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_FCAM_CNSTR_AREA_S.version );
        if(SERL_ADS_CASP_FCAM_CNSTR_AREA_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_fcam_cnstr_area_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_FCAM_CNSTR_AREA_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_FCAM_CNSTR_AREA_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_fcam_cnstr_area_S */
u32 SERL_ADS_DecodeStruct_CASP_fcam_cnstr_area_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_fcam_cnstr_area_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_FCAM_CNSTR_AREA_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_fcam_cnstr_area_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

