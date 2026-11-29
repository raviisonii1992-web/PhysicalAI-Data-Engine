#ifndef CASP_ACCEL_WITH_COVAR_MATRIX2POLYLINES_H_
#define CASP_ACCEL_WITH_COVAR_MATRIX2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_obj.h"
#include "CASP_covar_matrix_P.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert_accel_with_covar_matrix2p(const CASP_accel_with_covar_matrix_S *vel, das::polc::Point *center, das::polc::Polyline *line);
bool set_values_accel_with_covar_matrix2p(const CASP_accel_with_covar_matrix_S *vel, das::polc::Polyline *line);

#endif 
