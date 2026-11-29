#ifndef CASP_FLX_UCL2POLYLINES_H_
#define CASP_FLX_UCL2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_flx_untracked_contour_list.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert_flx_ucl2p(const CASP_flx_untracked_contour_list_S *type, das::polc::PolylineFrame *frame);
bool set_values_flx_segment2p(CASP_flx_contour_segment_S *flx_segment, das::polc::Polyline *line);

#endif 
