#ifndef CASPSCALAFOF2POLYLINES_H_
#define CASPSCALAFOV2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_field_of_view.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert(const CASP_field_of_view_S *sol, das::polc::PolylineFrame *frame);
#endif 
