#ifndef CASP_VEL_WITH_COVAR_MATRIX2POLYLINES_H_
#define CASP_VEL_WITH_COVAR_MATRIXPOLYLINES_H_
#include "PolylineInterface.h"
#include "casp_vel_with_covar_matrix.h"
#include "CASP_covar_matrix_P.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert_abs_vel_with_covar_matrix2p(const CASP_vel_with_covar_matrix_S *vel, das::polc::Point *center, das::polc::Polyline *line);
bool convert_rel_vel_with_covar_matrix2p(const CASP_vel_with_covar_matrix_S *vel, das::polc::Point *center, das::polc::Polyline *line);
bool set_values_vel_with_covar_matrix2p(const CASP_vel_with_covar_matrix_S *vel, das::polc::Polyline *line);

#endif 
