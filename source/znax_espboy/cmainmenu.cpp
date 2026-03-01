#include "framebuffer.h"
#include "common.h"
#include "cmainmenu.h"
#include "sound.h"
#include "images/titlescreen_RGB565_LE.h"
#include "images/play1_RGB565_LE.h"
#include "images/play2_RGB565_LE.h"
#include "images/highscores1_RGB565_LE.h"
#include "images/highscores2_RGB565_LE.h"
#include "images/credits1_RGB565_LE.h"
#include "images/credits2_RGB565_LE.h"

// constructor of main menu will Load the graphics and set the current selection to 1 (io newgame)
CMainMenu* CMainMenu_Create()
{
    CMainMenu* Result = (CMainMenu*) malloc(sizeof(CMainMenu));
    Result->Selection = 1;
    return Result;
}

// destructor
void CMainMenu_Destroy(CMainMenu* MainMenu)
{
    free(MainMenu);
    MainMenu = NULL;
}

// return the current selection
int CMainMenu_GetSelection(CMainMenu* MainMenu) 
{
    return MainMenu->Selection;
}

// Increase the selection if it goes to far set i to the first selection
void CMainMenu_NextItem(CMainMenu* MainMenu)
{
    MainMenu->Selection++;
    if (MainMenu->Selection == 4)
        MainMenu->Selection = 1;
    playMenuSelectSound();
}

// decrease the selection if it goes to low set it to the last selection
void CMainMenu_PreviousItem(CMainMenu* MainMenu)
{
    MainMenu->Selection--;
    if (MainMenu->Selection == 0)
        MainMenu->Selection = 4;
    playMenuSelectSound();
}

// Draw the main menu
void CMainMenu_Draw(CMainMenu* MainMenu)
{
    bufferDrawImage(fb,0,0,titlescreen_data,titlescreen_width,titlescreen_height,false,true,false);
    if (MainMenu->Selection == 1)
    {
        bufferDrawImageTransparent(fb,(WINDOW_WIDTH-play2_width) >> 1 ,83*SCALE,play2_data,play2_width,play2_height,false,true,false,COLOR_TRANSPARENT);
    }
    else
    {
        bufferDrawImageTransparent(fb,(WINDOW_WIDTH-play1_width) >> 1 ,83*SCALE,play1_data,play1_width,play1_height,false,true,false,COLOR_TRANSPARENT);
    }

    if (MainMenu->Selection == 2)
    {
        bufferDrawImageTransparent(fb,(WINDOW_WIDTH-highscores2_width) >> 1 ,123*SCALE,highscores2_data,highscores2_width,highscores2_height,false,true,false,COLOR_TRANSPARENT);
    }
    else
    {
        bufferDrawImageTransparent(fb,(WINDOW_WIDTH-highscores1_width) >> 1 ,123*SCALE,highscores1_data,highscores1_width,highscores1_height,false,true,false,COLOR_TRANSPARENT);
    }


    if (MainMenu->Selection == 3)
    {
        bufferDrawImageTransparent(fb,(WINDOW_WIDTH-credits2_width) >> 1 ,163*SCALE,credits2_data,credits2_width,credits2_height,false,true,false,COLOR_TRANSPARENT);
    }
    else
    {
        bufferDrawImageTransparent(fb,(WINDOW_WIDTH-credits1_width) >> 1 ,163*SCALE,credits1_data,credits1_width,credits1_height,false,true,false,COLOR_TRANSPARENT);
    }
}
