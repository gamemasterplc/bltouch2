#include "map/work.h"
#include "map/util.h"
#include "map/chr.h"
#include "map/pad.h"

#include "pad.h"
#include "touch.h"

#include "bl_types.h"


void Map_PadRead(int chrNo)
{
    int i;
    //BUG: Both sides of assignment should use same chrNo
    for(i=15; i>0; i--) {
        Map_Work.chr[chrNo].btnDown[i] = Map_Work.chr[MAP_CHR_SHIRO].btnDown[i-1];
        Map_Work.chr[chrNo].btn[i] = Map_Work.chr[MAP_CHR_SHIRO].btn[i-1];
    }
    Map_Work.chr[chrNo].btnDown[i] = BL_PadWork->local.btnDown;
    Map_Work.chr[chrNo].btn[i] = BL_PadWork->local.btn;
}

//TODO: Place somewhere better
extern void Map_SwimTouchRead(int chrNo);

void Map_TouchRead(int chrNo)
{
    switch(Map_Work.area) {
        case MAP_AREA_STAR_A1P4:
            Map_SwimTouchRead(chrNo);
            break;
        
        case MAP_AREA_STAR_A2P5:
            if(MapSave_GetFlag(MAPFLAG(MAP_FLAG_PLAYER, 1))) {
                return;
            }
        default:
            Map_TouchMoveRead(chrNo);
            break;
    }
    if(Map_Work.area == MAP_AREA_STAR_A1P4) {
        MapChr_SetSpeed(chrNo, 2);
    } else {
        MapChr_UpdateSpeed(chrNo);
    }
}

//Has r4 and r6 regswap
BLBool Map_TouchMoveRead(int chrNo)
{
    u8 x, y;
    s16 dx;
    s16 dy;
    s32 *angle;
    
    
    if(!Map_Work.touchEnable) {
        Map_Work.touchOn = BL_FALSE;
        Map_Work.chr[chrNo].targetSpeed = 0;
        return BL_FALSE;
    }
    if(!BL_TouchGetHold(&x, &y)) {
        Map_Work.touchOn = BL_FALSE;
        Map_Work.chr[chrNo].targetSpeed = 0;
        return BL_FALSE;
    }
    Map_Work.touchOn = BL_TRUE;
    Map_Work.touchX = x;
    Map_Work.touchY = y;
    dx = x-(Map_Work.chr[chrNo].posScreen.x >> FX32_SHIFT);
    dy = y-(Map_Work.chr[chrNo].posScreen.y >> FX32_SHIFT);
    
    angle = &Map_Work.chr[chrNo].targetAngle;
    *angle = Map_UtilAngle(dx, dy);
    Map_Work.chr[chrNo].targetSpeed = (dx*dx)+(dy*dy);
    Map_Work.chr[chrNo].dir = Map_UtilGetDir8(*angle);
    return BL_TRUE;
}