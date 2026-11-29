#ifndef CASPSCALASPG2POLYLINES_H_
#define CASPSCALASPG2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_semantic_freespace.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert(const CASP_semantic_freespace_S *sol, das::polc::PolylineFrame *frame);
#endif 
