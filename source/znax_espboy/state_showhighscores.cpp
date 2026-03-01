
#include "framebuffer.h"
#include "gamefuncs.h"
#include "common.h"
#include "sound.h"
#include "state_showhighscores.h"
#include "images/highscores_RGB565_LE.h"
#include "lib/ESPboyInit.h"

int ScoreType;
    
void ShowHighScoresInit()
{
    ScoreType = GameType;
}

void ShowHighScores()
{
    if (GameState == GSShowHighScoresInit)
    {
        ShowHighScoresInit();
        GameState = GSShowHighScores;
    }

    uint16_t TextColor = rgb565(102,115,152);
    int Teller = 0;
    char Text[250];
    if ((currButtons & PAD_ACT) && !(prevButtons & PAD_ACT))
    {
        
        if (ScoreType == Fixed)
        {
            playMenuAcknowlege();
            ScoreType = Relative;
        }
        else
        {
            playMenuBackSound();
            GameState = GSTitleScreenInit;
        }
    }
    if ((currButtons & PAD_ESC) && !(prevButtons & PAD_ESC))
    {
        playMenuBackSound();
        GameState = GSTitleScreenInit;
    }
        
    bufferDrawImage(fb, 0, 0, highscores_data, highscores_width, highscores_height, false, true, false);	
    switch(ScoreType)
    {
        case Fixed :
            sprintf(Text,"Fixed Timer" );
            break;
        case Relative :
            sprintf(Text,"Relative Timer" );
            break;
    }

    bufferPrint(fb, (WINDOW_WIDTH - (strlen(Text)*6)) >> 1,226*SCALE,Text,TextColor,TextColor,1, font);
    
    for(Teller = 0;Teller<10;Teller++)
    {
        sprintf(Text,"%2d.%s",Teller+1,saveData.HighScores[ScoreType][Teller].PName);
	    bufferPrint(fb,3*SCALE,(62+Teller*16)*SCALE,Text,TextColor,TextColor,1, font);
	    sprintf(Text,"%7ld",saveData.HighScores[ScoreType][Teller].PScore);
	    bufferPrint(fb,155*SCALE,(62+Teller*16)*SCALE,Text,TextColor,TextColor,1, font);
    }
}
