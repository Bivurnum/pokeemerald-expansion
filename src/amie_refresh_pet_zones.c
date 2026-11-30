#include "global.h"
#include "amie_refresh.h"

const struct AmieZone AmieRefreshPetZones[PET_ZONES_COUNT][NUM_AMIE_PET_AREAS] =
{
    [PET_ZONES_BASIC] =
    {
        {
            .type = PET_TYPE_NONE,
        },
    },
    [PET_ZONES_CHARMELEON] =
    {
        { // Tail fire
            .type = PET_TYPE_BURN,
            .leftX = 150,
            .rightX = 184,
            .topY = 70,
            .bottomY = 100,
        },
        { // Body
            .type = PET_TYPE_GOOD,
            .leftX = 70,
            .rightX = 170,
            .topY = 90,
            .bottomY = 150,
        },
        { // Head
            .type = PET_TYPE_GOOD,
            .leftX = 70,
            .rightX = 120,
            .topY = 60,
            .bottomY = 91,
        },
    }
};

const struct AmieZone AmieRefreshFeedZones[FEED_ZONES_COUNT] =
{
    [FEED_ZONE_BASIC] =
    {
        .leftX = 0,
    },
    [FEED_ZONE_CHARMELEON] =
    {
        .leftX = 60,
        .rightX = 110,
        .topY = 90,
        .bottomY = 120,
    },
};
