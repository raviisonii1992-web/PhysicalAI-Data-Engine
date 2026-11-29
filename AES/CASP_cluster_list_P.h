#ifndef CASP_CLUSTER_LIST_TYPE2POLYLINES_H_
#define CASP_CLUSTER_LIST_TYPE2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_cluster_list.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert(const CASP_cluster_list_S *cluster, das::polc::PolylineFrame *frame);

#endif 
