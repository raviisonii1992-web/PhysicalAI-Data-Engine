#ifndef CASP_CLASSIFICATION_INFO2POLYLINES_H_
#define CASP_CLASSIFICATION_INFO2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_obj.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert_classification_info2p(const CASP_classification_info_S *info, das::polc::Polyline *line);
bool set_values_classification_info2p(const CASP_classification_info_S *info, das::polc::Polyline *line);

#endif 
