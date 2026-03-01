
#include "framebuffer.h"
#include "gamefuncs.h"
#include "common.h"
#include "state_intro.h"
#include "images/intro1_RGB565_LE.h"
#include "images/intro2_RGB565_LE.h"
#include "lib/ESPboyInit.h"

int IntroScreenNr;

void IntroInit()
{
    IntroScreenNr = 1;
    Time = millis();
}

void Intro()
{
    if(GameState == GSIntroInit)
    {
        IntroInit();
        GameState = GSIntro;
    }
    if(currButtons & PAD_ANY)
    {
        GameState = GSTitleScreenInit;
    }

     
    switch(IntroScreenNr)
    {
        case 1 :
            bufferDrawImage(fb,0,0,intro1_data, intro1_width, intro1_height, false, true, false);
            break;
        case 2 :
            bufferDrawImage(fb,0,0,intro2_data, intro2_width, intro2_height, false, true, false);
            break;
    }

    if(Time + 3700 < millis())
    {
        IntroScreenNr++;
        if(IntroScreenNr > 2)
            GameState = GSTitleScreenInit;
        Time = millis();
    }

}
