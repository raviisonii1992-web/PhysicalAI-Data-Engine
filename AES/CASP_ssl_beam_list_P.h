#ifndef CASPSSL2POLYLINES_H_
#define CASPSSL2POLYLINES_H_
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>
#include "PolylineInterface.h"
#include "casp_ssl_beam_list.h"
bool convert(const CASP_ssl_beam_list_S *sol, das::polc::PolylineFrame *frame);
#endif 
