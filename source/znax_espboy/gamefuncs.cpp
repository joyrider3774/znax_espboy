#include <EEPROM.h>
#include <stdint.h>
#include <stdio.h>
#include "framebuffer.h"
#include "common.h"
#include "defines.h"
#include "lib/ESPboyInit.h"

#define SAVE_MAGIC 0xDADA

uint8_t calcCRC(void *data, size_t len) {
  uint8_t crc = 0;
  uint8_t *ptr = (uint8_t *)data;
  for (size_t i = 0; i < len; i++) {
    crc ^= ptr[i];
    for (byte j = 0; j < 8; j++) {
      if (crc & 0x80)
        crc = (crc << 1) ^ 0x07;
      else
        crc <<= 1;
    }
  }
  return crc;
}

void LoadHighScores()
{
    EEPROM.begin(sizeof(SaveData));
    EEPROM.get(0, saveData);
    //needs to be -uint8t size because of crc not included in calculation
    uint8_t crc = calcCRC(&saveData, sizeof(SaveData) - sizeof(uint8_t));
    if (saveData.magic != SAVE_MAGIC || saveData.crc != crc) 
    {
        Serial.println("EEPROM invalid, loading defaults");
        memset(&saveData, 0, sizeof(SaveData));
        saveData.magic = SAVE_MAGIC;

        for (int Teller = 0;Teller<10;Teller++)
 	    {
 	        sprintf(saveData.HighScores[Fixed][Teller].PName,"%s","joyrider");
 	        sprintf(saveData.HighScores[Relative][Teller].PName,"%s","joyrider");
 	        saveData.HighScores[Fixed][Teller].PScore = 0;
 	        saveData.HighScores[Relative][Teller].PScore = 0;
 	    }
    }
    else
    {
        Serial.println("EEPROM valid, loaded scores");
    }
}

void SaveHighScores()
{
    saveData.crc = calcCRC(&saveData, sizeof(SaveData) - sizeof(uint8_t));
    EEPROM.begin(sizeof(SaveData));
    EEPROM.put(0, saveData);
    bool ok = EEPROM.commit();
    Serial.printf("Save %s, crc: 0x%02X\n", ok ? "OK" : "FAILED", saveData.crc);
}

void DrawStatusBar()
{
    char Text[200];
    if(AddToScore == 0)
        sprintf(Text,"T:%02d:%02d     S:%d",Timer/60,Timer%60,Score);
    else
    {
        if(GameType == Relative)
            sprintf(Text,"T:%02d:%02d+%03d S:%d+%d",Timer/60,Timer%60,AddToScore/400,Score, AddToScore);
        else
            sprintf(Text,"T:%02d:%02d     S:%d+%d",Timer/60,Timer%60,Score, AddToScore);
    }

    bufferPrint(fb,10*SCALE, 16*SCALE, Text, rgb565(255,255,255), rgb565(255,255,255), 1, font);
}

char chr(int ascii)
{
	return((char)ascii);
}

int ord(char chr)
{
	return((int)chr);
}

