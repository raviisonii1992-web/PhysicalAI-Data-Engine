#ifndef CASP_MOTION_TYPE2POLYLINES_H_
#define CASP_MOTION_TYPE2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_motion_type.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert_motion_type2p(const CASP_motion_type_E *type, das::polc::Polyline *line);
bool set_values_motion_type2p(const CASP_motion_type_E *type, das::polc::Polyline *line);

#endif 
