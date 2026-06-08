#include "utils/music.h"
#include "../../LP_MSPM0G3507/MKII.h"
#include "../../LP_MSPM0G3507/scheduler.h"
#include "../../LP_MSPM0G3507/tone_pitch.h"
#include "C:/Users/cheer/LP_MSPM0G3507/bsp.h"
#include "melodies/fairy_fountain.h"
#include "utils/lcd.h"
#include "utils/pwm.h"
#include <stdint.h>

#define NUMBER_OF_TASKS 1

static MusicPlayer_t BuzzerPlayer = {.song = fairy_fountain_melody,
                                     .currentIndex = 0,
                                     .ticksElapsed = 0,
                                     .isPlaying = 0};

static void MusicTask(void *PlayerParam);

static TaskType Tasks[NUMBER_OF_TASKS] = {{
    &MusicTask,           // Task
    0,                    // Counter
    1,                    // Period (10ms)
    (void *)&BuzzerPlayer // Parameter
}};

TaskType *TaskTable = &Tasks[0];
uint32_t TaskTableSize = NUMBER_OF_TASKS;

static void MusicTask(void *PlayerParam)
{
  MusicPlayer_t *player = (MusicPlayer_t *)PlayerParam;

  uint32_t s1_curr = BP_ReadS1();
  uint32_t s2_curr = BP_ReadS2();
  if (s1_curr == 0 && player->isPlaying == 0)
  {
    player->isPlaying = 1;
  }

  if (s2_curr == 0 && player->isPlaying == 1)
  {
    player->isPlaying = 0;
  }

  if (player->isPlaying == 0)
  {
    pwm_mute();
    return;
  }

  Note_t currentNote = player->song[player->currentIndex];

  if (player->ticksElapsed == 0)
  {
    lcd_updateChar(currentNote.name);
    if (currentNote.frequency == 0)
    {
      pwm_mute(); // Mute for rests
    }
    else
    {
      pwm_loadNote(currentNote.frequency);
    }
  }

  player->ticksElapsed++;

  if (player->ticksElapsed >= currentNote.duration)
  {
    player->currentIndex++;
    player->ticksElapsed = 0;

    if (player->song[player->currentIndex].duration == 0)
    {
      player->currentIndex = 0;
    }
  }
}

void music_tasks_init()
{
  __disable_irq();

  // Set Systick to fire every 10 milliseconds
  uint32_t TaskSchedulePeriod = 320000;
  SysTick_Config(TaskSchedulePeriod);

  __enable_irq();
}
