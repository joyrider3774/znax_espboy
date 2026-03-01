
#include "framebuffer.h"
#include "gamefuncs.h"
#include "common.h"
#include "cworldparts.h"
#include "cselector.h"
#include "state_game.h"
#include "lib/ESPboyInit.h"
#include "sound.h"

void GameInit()
{
    AddToScore = 0;
    if(GameType == Relative)
        Timer = 150;
    else
        Timer = 300;
    Time = millis();
    ScoreTimer = 0;
    Selector->CurrentPoint.X = NrOfCols / 2;
    Selector->CurrentPoint.Y = NrOfRows / 2;
    // SelectMusic(musNone, 0);
    // SelectMusic(musStart, 0);
}

void Game()
{
    if (GameState == GSGameInit)
    {
        GameInit();
        GameState = GSGame;
    }
    
    if ((currButtons & PAD_LEFT) && !(prevButtons & PAD_LEFT))
        CSelector_SetPosition(Selector, Selector->CurrentPoint.X -1,Selector->CurrentPoint.Y);
    if ((currButtons & PAD_RIGHT) && !(prevButtons & PAD_RIGHT))        
        CSelector_SetPosition(Selector, Selector->CurrentPoint.X +1,Selector->CurrentPoint.Y);
    if ((currButtons & PAD_UP) && !(prevButtons & PAD_UP))
        CSelector_SetPosition(Selector, Selector->CurrentPoint.X,Selector->CurrentPoint.Y-1);
    if ((currButtons & PAD_DOWN) && !(prevButtons & PAD_DOWN))
        CSelector_SetPosition(Selector, Selector->CurrentPoint.X,Selector->CurrentPoint.Y+1);
    if ((currButtons & PAD_ESC) && !(prevButtons & PAD_ESC))
    {
        playMenuBackSound();
        GameState = GSTitleScreenInit;
    }
    if ((currButtons & PAD_ACT) && !(prevButtons & PAD_ACT))
    {
        AddToScore+= CWorldParts_Select(World, Selector->CurrentPoint.X,Selector->CurrentPoint.Y);
        if(AddToScore != 0)
        {
            ScoreTimer = millis() + 700;
        }
    }
    CWorldParts_Draw(World);
    CSelector_Draw(Selector);
    if(AddToScore !=0)
    {
        if(ScoreTimer <= millis())
        {
            ScoreTimer = 0;
            Score +=AddToScore;
            if (GameType == Relative)
                Timer += AddToScore / 400;
            AddToScore = 0;
        }
    }
    DrawStatusBar();
    if (Time +1000 < millis())
    {
        Timer-= 1;
        switch (Timer)
        {
            case 60*3 :
                SelectMusic(musNone,0);
                SelectMusic(mus5Min,0);
                break;
            case 60:
                SelectMusic(musNone,0);
                SelectMusic(mus3Min,0);
                break;
            case 3 :
                playThreeSound();
                break;
            case 2 :
                playTwoSound();
                break;
            case 1 :
                playOneSound();
                break;
            case 0 :
                if(ScoreTimer != 0)
                {
                    Score += AddToScore;
                    if(GameType == Relative)
                        Timer += AddToScore / 200;
                }
                if(Timer == 0)
                {
                    //if (GlobalSoundEnabled)
                    //    Mix_PlayChannel(-1,Sounds[SND_TIMEOVER],0);
                    GameState = GSTimeOverInit;
                }
                break;
        }
        Time = millis();
    }
}
