#ifndef CASPCAMERAOL2POLYLINES_H_
#define CASPCAMERAOL2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_camera_object_list.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert(const CASP_camera_object_list_S *sol, das::polc::PolylineFrame *frame);
#endif 
