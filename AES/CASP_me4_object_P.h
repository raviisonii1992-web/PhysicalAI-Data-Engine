#ifndef CASP_ME4_OBJECT2POLYLINES_H_
#define CASP_ME4_OBJECT2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_me4_object.h"

#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert(const CASP_me4_object_S *objects, u16 element_count, das::polc::PolylineFrame *frame);
bool convert_me4_object2p(const CASP_me4_object_S *sol, das::polc::PolylineFrame *frame);
bool convert_me4_object2box(const CASP_me4_object_S *sol, das::polc::Polyline *line);

#endif 
