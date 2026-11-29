#ifndef CASP_REFERENCE_POINT_TYPE2POLYLINES_H_
#define CASP_REFERENCE_POINT_TYPE2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_reference_point_type.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert_reference_point_type2p(const CASP_reference_point_type_E *point, das::polc::PlacementType *place);
#endif 
