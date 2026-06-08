#ifndef MUSIC_UTIL_H_
#define MUSIC_UTIL_H_

#include <stdint.h>

typedef struct
{
  uint32_t frequency;
  uint32_t duration;
  const char *name;
} Note_t;

typedef struct
{
  const Note_t *song;
  uint32_t currentIndex;
  uint32_t ticksElapsed;
  uint32_t isPlaying;
} MusicPlayer_t;

void music_tasks_init();

#endif