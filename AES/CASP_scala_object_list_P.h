#ifndef CASPSCALAOL2POLYLINES_H_
#define CASPSCALAOL2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_scala_object_list.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert(const CASP_scala_object_list_S *sol, das::polc::PolylineFrame *frame);
#endif 
