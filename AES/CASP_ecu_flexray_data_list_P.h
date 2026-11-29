#ifndef CASP_FLX_ECU2POLYLINES_H_
#define CASP_FLX_ECU2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_ecu_flexray_data_list.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert_flx_ecu2p(const CASP_ecu_flexray_data_list_S *ddata, das::polc::PolylineFrame *frame);
bool set_values_flx_ecu2p(CASP_ecu_flexray_data_list_S *ddata, das::polc::Polyline *line);

#endif 
