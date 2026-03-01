
#include "framebuffer.h"
#include "cgametypemenu.h"
#include "gamefuncs.h"
#include "common.h"
#include "sound.h"
#include "state_gametypemenu.h"
#include "lib/ESPboyInit.h"

void GameTypeMenuInit()
{
    GameType = Fixed;
}
void GameTypeMenu()
{
    if (GameState == GSGameTypeMenuInit)
    {
        GameTypeMenuInit();
        GameState = GSGameTypeMenu;
    }
    if ((currButtons & PAD_UP) && !(prevButtons & PAD_UP))
        CGameTypeMenu_NextItem(MenuGameType);
    if ((currButtons & PAD_DOWN) && !(prevButtons & PAD_DOWN))    
        CGameTypeMenu_PreviousItem(MenuGameType);
    if ((currButtons & PAD_ACT) && !(prevButtons & PAD_ACT))
    {
        playMenuAcknowlege();
        switch(CGameTypeMenu_GetSelection(MenuGameType))
        {
            case Fixed:
                GameType = Fixed;
                break;
            case Relative:
                GameType = Relative;
                break;
        }
        GameState = GSReadyGoInit;
    }
    if ((currButtons & PAD_ESC) && !(prevButtons & PAD_ESC))
    {
        playMenuBackSound();
        GameState = GSTitleScreenInit;
    }
    CGameTypeMenu_Draw(MenuGameType);
}

