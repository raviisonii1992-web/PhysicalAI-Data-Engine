#ifndef CASP_TRACKED_CONTOUR_LIST_TYPE2POLYLINES_H_
#define CASP_TRACKED_CONTOUR_LIST_TYPE2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_tracked_contour_list.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert(const CASP_tracked_contour_list_S *tracked_contour_list, das::polc::PolylineFrame *frame);

#endif 
