#ifndef I_ODOCEXTINPUTCONVERTER_H
#define I_ODOCEXTINPUTCONVERTER_H

#include "tmp_pdf.h"
#include "avpm_egomotion.h"
#include "odoc.h"

constexpr float kMeterToMillimeterFactor = 1000.0;  // magic number to convert from mm to m
constexpr float kMeterToCentimeterFactor = 100.0;   // magic number to convert from m to cm
constexpr float kRadianToDegreeFactor = 57.2958;    // magic number to convert from radian to degree
constexpr float kLsmsAngleFactor = 182.0444;        // magic number to 65536.0 / 360.0
constexpr float kDegreeMax = 360.0;                 // magic number to define max of degree
constexpr float kRadToDegreeFactor = (180.0 / 3.1415926535897932384626);


/**
 * @brief This interface is a private interface to calculate Inertial timestamp and check and add the overflow if exists
 * @ingroup VehSignalProxy
 * @param[in] egDynamicRawData of the type em_avp::EgoMotionRx::egDynamicType
 * @return Inertial timestamp
 * @requirements
 * @req{}
 * @verification
 * @vunit
 */
static int64_t CalculateTimestampInertial_1us(EgoMotionDynamicData& eg_dynamic_raw_data);

double NormAng360(double ang);

/// @brief Convert from Rad to degree.
constexpr inline float ConvertRadsToDegree(const float busRads);

/// @brief Convert from Deg to U16.
uint16_t ConvertDegToU16f(double ang);

/// @brief Function to limit a value between a lower bound and an upper bound
template <typename Base, typename Bound>
Base Clamp(const Base& value, const Bound& lower_bound, const Bound& upper_bound);

void ProcessEgoMotionToLsmsOdocExtInput(EgoMotionDynamicData& eg_dynamic_raw_data,
                                               ODOC_ext_input_S& rx_data);

#endif  /* I_ODOCEXTINPUTCONVERTER_H */
