/******************************************************************************/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

#ifndef OBEN_ROAD_CONVERTER_H
#define OBEN_ROAD_CONVERTER_H

#include "dstdint.h"
#include "tmp_pdf.h"

#include "casp_lne.h"
#include "casp_rat.h"

namespace OBEN
{
enum LaneAssignment {
    OBEN_LA_LEFT_LEFT = 0U,
    OBEN_LA_LEFT = 1U,
    OBEN_LA_EGO = 2U,
    OBEN_LA_RGHT = 3U,
    OBEN_LA_RGHT_RGHT = 4U,
    OBEN_LA_INVALID = 5U,
};

enum PathAssignment {
    OBEN_PA_LEFT = 0U,
    OBEN_PA_EGO = 1U,
    OBEN_PA_RGHT = 2U,
    OBEN_PA_INVALID = 3U,
};

class RoadConverter {
 public:
    u8 NumIndex(const LaneAssignment& lane_assignment) const;
    u8 NumIndex(const PathAssignment& path_assignment) const;
    CASP_lane_id_E LaneId(const LaneAssignment& lane_assignment) const;
    CASP_lane_id_E LaneId(const PathAssignment& path_assignment) const;
    LaneAssignment GetAfterElc(const LaneAssignment& lane_assignment, const CASP_lane_change_direction_E& elc_direction) const;
    bool_T IsOnTheLeftOf(const LaneAssignment &from, const LaneAssignment &to) const;
    bool_T IsOnTheLeftOf(const PathAssignment &from, const PathAssignment &to) const;

    static const u8 OBEN_LANE_IDX_COUNT = 6U;
    static const u8 OBEN_PATH_IDX_COUNT = 4U;
    static const LaneAssignment LANE_INDICES[RoadConverter::OBEN_LANE_IDX_COUNT];
    static const PathAssignment PATH_INDICES[RoadConverter::OBEN_PATH_IDX_COUNT];

 private:
    LaneAssignment GetAdjacentLeft(const LaneAssignment& lane_assignment) const;
    LaneAssignment GetAdjacentRght(const LaneAssignment& lane_assignment) const;
};

} // namespace OBEN

#endif // OBEN_ROAD_CONVERTER_H
