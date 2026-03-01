
#include "framebuffer.h"
#include "gamefuncs.h"
#include "common.h"
#include "cworldparts.h"
#include "sound.h"
#include "state_readygo.h"
#include "images/background_RGB565_LE.h"
#include "images/ready_RGB565_LE.h"
#include "images/go_RGB565_LE.h"
#include "lib/ESPboyInit.h"

void ReadyGoInit()
{
    srand(micros());
    CWorldParts_NewGame(World);
    Score = 0;
    Time = millis();
    Counter=0;
    if(GameType == Relative)
        Timer = 150;
    else
        Timer = 300;
}
void ReadyGo()
{
    
    if(GameState == GSReadyGoInit)
    {
        ReadyGoInit();
        GameState = GSReadyGo;
    }
    
    if ((currButtons & PAD_ESC) && !(prevButtons & PAD_ESC))
    {
        playMenuBackSound();
        GameState = GSTitleScreenInit;
    }

       
    CWorldParts_Draw(World);
    switch(Counter)
    {
        case 1 :
            bufferDrawImageTransparent(fb,(WINDOW_WIDTH-ready_width) >> 1, (WINDOW_HEIGHT - ready_height) >> 1, ready_data, ready_width, ready_height, false, true, false, COLOR_TRANSPARENT);
            break;
        case 2 :
            bufferDrawImageTransparent(fb,(WINDOW_WIDTH-go_width) >> 1, (WINDOW_HEIGHT - go_height) >> 1, go_data, go_width, go_height, false, true, false, COLOR_TRANSPARENT);
            break;
        case 3 :
            GameState = GSGameInit;
            break;
    }
    DrawStatusBar();
    if (Time < millis())
    {
        Counter++;
        if(Counter == 1)
        {
            SelectMusic(musNone, 0);
            SelectMusic(musReady, 0);
        }
        if (Counter == 2)
        {
            SelectMusic(musNone, 0);
            SelectMusic(musGo, 0);
            Time = millis() + 400;
        }
        else
            Time = millis() + 900;
    }

}

