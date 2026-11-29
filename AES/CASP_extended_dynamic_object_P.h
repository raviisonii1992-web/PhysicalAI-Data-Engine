#ifndef CASP_EXTENDED_DYNAMIC_OBJECT2POLYLINES_H_
#define CASP_EXTENDED_DYNAMIC_OBJECT2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_dynamic_object_list.h"
#include "casp_me4_ext_obj_info_list.h"

#include "CASP_accel_with_covar_matrix_P.h"
#include "CASP_box_P.h"
#include "CASP_classification_info_P.h"
#include "CASP_motion_type_P.h"
#include "CASP_reference_point_type_P.h"
#include "CASP_track_P.h"
#include "CASP_vel_with_covar_matrix_P.h"

#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

void convert(const CASP_dynamic_object_list_S *DynamicList, const CASP_me4_ext_object_info_list_S *ExtendedObjList, const CASP_dynamic_object_S *objects, u16 element_count, das::polc::PolylineFrame *frame);
void convert_extended_dynamic_object2p(const CASP_dynamic_object_list_S *DynamicList, const CASP_me4_ext_object_info_list_S *ExtendedObjList, const CASP_dynamic_object_S *object, das::polc::PolylineFrame *frame);
void convert_dynamic_object2box(const CASP_dynamic_object_S *sol, das::polc::Polyline *line);
#endif 
