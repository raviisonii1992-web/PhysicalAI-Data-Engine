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

#include "oben_road_converter.hpp"

namespace OBEN
{

const LaneAssignment RoadConverter::LANE_INDICES[] =
{
    OBEN_LA_LEFT_LEFT,
    OBEN_LA_LEFT,
    OBEN_LA_EGO,
    OBEN_LA_RGHT, 
    OBEN_LA_RGHT_RGHT,
    OBEN_LA_INVALID
};

const PathAssignment RoadConverter::PATH_INDICES[] =
{
    OBEN_PA_LEFT,
    OBEN_PA_EGO,
    OBEN_PA_RGHT,
    OBEN_PA_INVALID
};

u8 RoadConverter::NumIndex(const LaneAssignment& lane_assignment) const
{
    return static_cast<u8>(lane_assignment);
}

u8 RoadConverter::NumIndex(const PathAssignment& path_assignment) const
{
    return static_cast<u8>(path_assignment);
}

CASP_lane_id_E RoadConverter::LaneId(const LaneAssignment& lane_assignment) const
{
    CASP_lane_id_E lane_id = CASP_LI_UNKNOWN;

    switch (lane_assignment)
    {
    case OBEN_LA_LEFT_LEFT:
        lane_id = CASP_LI_OUTSIDE_LEFT;
        break;
    case OBEN_LA_LEFT:
        lane_id = CASP_LI_LEFT;
        break;
    case OBEN_LA_EGO:
        lane_id = CASP_LI_EGO;
        break;
    case OBEN_LA_RGHT:
        lane_id = CASP_LI_RIGHT;
        break;
    case OBEN_LA_RGHT_RGHT:
        lane_id = CASP_LI_OUTSIDE_RIGHT;
        break;
    default: //OBEN_LA_INVALID
        // keep lane_id CASP_LI_UNKNOWN;
        break;
    }
    return lane_id;
}

CASP_lane_id_E RoadConverter::LaneId(const PathAssignment& path_assignment) const
{
    CASP_lane_id_E lane_id = CASP_LI_UNKNOWN;

    switch (path_assignment)
    {
    case OBEN_PA_LEFT:
        lane_id = CASP_LI_LEFT;
        break;
    case OBEN_PA_EGO:
        lane_id = CASP_LI_EGO;
        break;
    case OBEN_PA_RGHT:
        lane_id = CASP_LI_RIGHT;
        break;
    default: //case OBEN_PA_INVALID:
        // keep lane_id CASP_LI_UNKNOWN;
        break;
    }
    return lane_id;
}

LaneAssignment RoadConverter::GetAfterElc(const LaneAssignment& lane_assignment, const CASP_lane_change_direction_E& elc_direction) const
{
    LaneAssignment new_lane_assignment = OBEN_LA_INVALID;
    if (elc_direction == CASP_LCD_NO_CHANGE)
    {
        new_lane_assignment = lane_assignment;
    }
    else
    {
        if (elc_direction == CASP_LCD_LEFT)
        {
            new_lane_assignment = GetAdjacentRght(lane_assignment);
        }
        else // CASP_LCD_RIGHT
        {
            new_lane_assignment = GetAdjacentLeft(lane_assignment);
        }
    }
    return new_lane_assignment;
}

LaneAssignment RoadConverter::GetAdjacentLeft(const LaneAssignment& lane_assignment) const
{
    LaneAssignment adjacent_lane_assignment = OBEN_LA_INVALID;
    switch (lane_assignment)
    {
    case OBEN_LA_LEFT_LEFT:
        adjacent_lane_assignment = OBEN_LA_INVALID;
        break;
    case OBEN_LA_LEFT:
        adjacent_lane_assignment = OBEN_LA_LEFT_LEFT;
        break;
    case OBEN_LA_EGO:
        adjacent_lane_assignment = OBEN_LA_LEFT;
        break;
    case OBEN_LA_RGHT:
        adjacent_lane_assignment = OBEN_LA_EGO;
        break;
    case OBEN_LA_RGHT_RGHT:
        adjacent_lane_assignment = OBEN_LA_RGHT;
        break;
    default: //case OBEN_LA_INVALID:
        // keep LaneAssignment INVALID
        break;
    }
    return adjacent_lane_assignment;
}

LaneAssignment RoadConverter::GetAdjacentRght(const LaneAssignment& lane_assignment) const
{
    LaneAssignment adjacent_lane_assignment = OBEN_LA_INVALID;
    switch (lane_assignment)
    {
    case OBEN_LA_LEFT_LEFT:
        adjacent_lane_assignment = OBEN_LA_LEFT;
        break;
    case OBEN_LA_LEFT:
        adjacent_lane_assignment = OBEN_LA_EGO;
        break;
    case OBEN_LA_EGO:
        adjacent_lane_assignment = OBEN_LA_RGHT;
        break;
    case OBEN_LA_RGHT:
        adjacent_lane_assignment = OBEN_LA_RGHT_RGHT;
        break;
    case OBEN_LA_RGHT_RGHT:
        adjacent_lane_assignment = OBEN_LA_INVALID;
        break;
    default: //case OBEN_LA_INVALID:
        // keep LaneAssignment INVALID
        break;
    }
    return adjacent_lane_assignment;
}

bool_T RoadConverter::IsOnTheLeftOf(const LaneAssignment &from, const LaneAssignment &to) const
{
    bool_T result = FALSE;
    if ((from == OBEN_LA_INVALID) || (to == OBEN_LA_INVALID))
    {
        // keep result FALSE
    }
    else
    {
        result = NumIndex(from) < NumIndex(to);
    }
    return result;
}

bool_T RoadConverter::IsOnTheLeftOf(const PathAssignment &from, const PathAssignment &to) const
{
    bool_T result = FALSE;
    if ((from == OBEN_PA_INVALID) || (to == OBEN_PA_INVALID))
    {
        // keep result FALSE
    }
    else
    {
        result = NumIndex(from) < NumIndex(to);
    }
    return result;
}

} // namespace OBEN
