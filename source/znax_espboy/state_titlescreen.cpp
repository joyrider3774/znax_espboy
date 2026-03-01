
#include "framebuffer.h"
#include "gamefuncs.h"
#include "common.h"
#include "cmainmenu.h"
#include "state_titlescreen.h"
#include "sound.h"
#include "lib/ESPboyInit.h"

void TitleScreenInit()
{

}

void TitleScreen()
{    
    if (GameState == GSTitleScreenInit)
    {
        TitleScreenInit();
        GameState = GSTitleScreen;
    }
    
    if ((currButtons & PAD_UP) && !(prevButtons & PAD_UP))
        CMainMenu_PreviousItem(MainMenu);
    if ((currButtons & PAD_DOWN) && !(prevButtons & PAD_DOWN))  
        CMainMenu_NextItem(MainMenu);
    if ((currButtons & PAD_ACT) && !(prevButtons & PAD_ACT))
    {      
        playMenuAcknowlege();
        switch(CMainMenu_GetSelection(MainMenu))
        {
            case 1:
                GameState = GSGameTypeMenuInit;
                break;
            case 2:
                //so that it shows both gameplay modes
                GameType = Fixed;
                GameState = GSShowHighScoresInit;
                break;
            case 3:
                GameState = GSCreditsInit;
                break;
            default:
                break;
        }
    }
    CMainMenu_Draw(MainMenu);
}
