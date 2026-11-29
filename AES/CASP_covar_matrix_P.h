#ifndef CASP_COVAR_MATRIX2POLYLINES_H_
#define CASP_COVAR_MATRIX2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_obj.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert_covar_matrix2p(const CASP_covar_matrix_S *covar, das::polc::Point *center, das::polc::Polyline *line);
bool set_values_covar_matrix2p(const CASP_covar_matrix_S *covar, const char *prefix, das::polc::Polyline *line);
#endif 
