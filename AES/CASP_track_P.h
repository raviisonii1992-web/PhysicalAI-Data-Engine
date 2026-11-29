#ifndef CASP_TRACKPOLYLINES_H_
#define CASP_TRACK2POLYLINES_H_
#include "PolylineInterface.h"
#include "casp_track.h"
#include <adtf_platform_inc.h>
#include <adtf_plugin_sdk.h>

bool convert_track2p(const CASP_track_S *track, das::polc::Polyline *line);
bool set_values_track2p(const CASP_track_S *track, das::polc::Polyline *line);

#endif 
