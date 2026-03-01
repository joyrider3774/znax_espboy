#include <stdlib.h>
#include <float.h>
#include <math.h>
#include <string.h>
#include "common.h"
#include "framebuffer.h"
#include "defines.h"
#include "common.h"
#include "cgametypemenu.h"
#include "cmainmenu.h"
#include "cselector.h"
#include "cworldparts.h"
#include "gamefuncs.h"
#include "state_gametypemenu.h"
#include "state_credits.h"
#include "state_titlescreen.h"
#include "state_timeover.h"
#include "state_readygo.h"
#include "state_intro.h"
#include "state_game.h"
#include "state_showhighscores.h"
#include "state_gethighscorename.h"
#include "gamefuncs.h"
#include "sound.h"
#include "lib/ESPboyInit.h"
#include "lib/ESPboyInit.cpp"
#include "lib/ESPboyMCP.cpp"
#include "lib/ESPboyLED.cpp"

ESPboyInit myESPboy;
const uint16_t timePerFrame =  1000000 / FPS; 
static float frameRate = 0;
static uint32_t currentTime = 0, lastTime = 0, frameTime = 0;
static bool endFrame = true;

uint32_t getFreeRam() { 
  return ESP.getFreeHeap();
}

void printDebugCpuRamLoad()
{
    if(debugMode)
    {
        int currentFPS = (int)frameRate;
        char debuginfo[80];
        
        int fps_int = (int)frameRate;
        int fps_frac = (int)((frameRate - fps_int) * 100);
        sprintf(debuginfo, "F:%3d.%2d R:%3d ", fps_int, fps_frac, getFreeRam());
        //Serial.println(debuginfo); 
        bufferPrint(fb, 0, 0, debuginfo, myESPboy.tft.color565(255,255,255), myESPboy.tft.color565(0,0,0), 1, font);
    }
}

void setup()
{   
    myESPboy.begin("Znax v1.0");
    //Serial.begin(115200);
    fb = createFramebuffer(myESPboy.tft.width(), myESPboy.tft.height(), true, false);
    LoadHighScores();
    initSound();
    initMusic();
    setSoundOn(true);
    setMusicOn(true);
    World = CWorldParts_Create();
    Selector = CSelector_Create(NrOfCols / 2, NrOfRows / 2);
    MenuGameType = CGameTypeMenu_Create();
    MainMenu = CMainMenu_Create();
    currentTime = micros();
    lastTime = 0;
}

void loop()
{
    currentTime = micros();
    frameTime  = currentTime - lastTime;  
    if((frameTime < timePerFrame) || !endFrame)
       return;     
    endFrame = false;
    frameRate = 1000000.0 / frameTime;
    lastTime = currentTime;
    musicTimer();
    prevButtons = currButtons;
    currButtons = myESPboy.getKeys();
    
    if((currButtons & PAD_UP) && (currButtons & PAD_DOWN) && !(prevButtons & PAD_DOWN))
        debugMode = !debugMode;
    
    switch(GameState)
    {
        case GSGame :
        case GSGameInit:
            Game();
            break;
        case GSTitleScreen:
        case GSTitleScreenInit:
            TitleScreen();
            break;
        case GSIntro :
        case GSIntroInit :
            Intro();
            break;
        case GSReadyGo:
        case GSReadyGoInit:
            ReadyGo();
            break;
        case GSTimeOver:
        case GSTimeOverInit:
            TimeOver();
            break;
        case GSCredits:
        case GSCreditsInit:
            Credits();
            break;
        case GSGameTypeMenu:
        case GSGameTypeMenuInit:
            GameTypeMenu();
            break;
        case GSShowHighScores:
        case GSShowHighScoresInit:
            ShowHighScores();
            break;
        case GSGetHighScoreName:
        case GSGetHighScoreNameInit:
            GetHighScoreName();
            break;
        default :
            break;
    }

    printDebugCpuRamLoad();
    myESPboy.tft.pushImage(0,0,fb->width,fb->height,fb->buffer);
    endFrame = true;
}
