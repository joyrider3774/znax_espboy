
#include "framebuffer.h"
#include "defines.h"
#include "gamefuncs.h"
#include "common.h"
#include "state_credits.h"
#include "sound.h"
#include "lib/ESPboyInit.h"
#include "images/titlescreen_RGB565_LE.h"
#include "images/credits_RGB565_LE.h"

void CreditsInit()
{

}

void Credits()
{
    if (GameState == GSCreditsInit)
    {
        CreditsInit();
        GameState = GSCredits;
    }
    
    if((currButtons & PAD_ANY) && !(prevButtons & PAD_ANY))
    {
        GameState = GSTitleScreenInit;
        playMenuBackSound();
    }
        
    bufferDrawImage(fb,0,0,titlescreen_data,titlescreen_width,titlescreen_height, false, true, false);
    bufferDrawImageTransparent(fb,33*SCALE,85*SCALE,credits_data,credits_width,credits_height, false, true, false, COLOR_TRANSPARENT);
}
