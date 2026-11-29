#ifndef CASP_BOX2POLYLINES_H_
#define CASP_BOX2POLYLINES_H_
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>
#include "casp_obj.h"
#include "PolylineInterface.h"
#include "CASP_reference_point_type_P.h"
bool convert_box2p(const CASP_box_S *box, das::polc::Polyline *line);
bool set_values_box(const CASP_box_S *box, das::polc::Polyline *line);
#endif 
