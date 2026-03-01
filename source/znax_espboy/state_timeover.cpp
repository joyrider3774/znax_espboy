
#include "framebuffer.h"

#include "gamefuncs.h"
#include "common.h"
#include "state_timeover.h"
#include "cworldparts.h"
#include "sound.h"
#include "state_gethighscorename.h"
#include "images/timeover_RGB565_LE.h"
#include "lib/ESPboyInit.h"

void TimeOverInit()
{
    Time = millis() + 1250;
    Counter=0;    
    Timer = 0;
    CWorldParts_DeSelect(World, false);
}

void TimeOver()
{
    int Teller1,Teller2;
    
    if (GameState == GSTimeOverInit)
    {
        TimeOverInit();
        GameState = GSTimeOver;
    }
    if ((currButtons & PAD_ESC) && !(prevButtons & PAD_ESC))
    {
        playMenuBackSound();
        GameState = GSTitleScreenInit;
    }

    CWorldParts_Draw(World);
    switch(Counter)
    {
        case 0 :
            bufferDrawImageTransparent(fb,(WINDOW_WIDTH-timeover_width) >> 1, (WINDOW_HEIGHT - timeover_height) >> 1, timeover_data, timeover_width, timeover_height, false, true, false, COLOR_TRANSPARENT);
            break;
    }
    DrawStatusBar();
    if (Time < millis())
    {
        GameState = GSGetHighScoreNameInit;
    }
}

