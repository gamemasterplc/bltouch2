#ifndef MAP_UTIL_H
#define MAP_UTIL_H

#include <nitro.h>

s8 Map_UtilGetDir8(fx32 angle);

static inline fx32 Map_UtilAngle(s16 x, s16 y)
{
    return FX_Atan2Idx(-y, x) >> 4;
}

#endif