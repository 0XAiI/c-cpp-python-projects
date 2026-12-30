#ifndef SOUND_H
#define SOUND_H

#include <SDL_mixer.h>
#include <stdbool.h>

typedef enum {
  SOUND_MOVE = 0,
  SOUND_CAPTURE,
  SOUND_CHECK,
  SOUND_CHECKMATE,
  SOUND_DRAW,
  SOUND_CASTLE,
  SOUND_PROMOTE
} SoundId;

typedef struct {
  Mix_Chunk *move;
  Mix_Chunk *capture;
  Mix_Chunk *check;
  Mix_Chunk *check_mate;
  Mix_Chunk *castle;
  Mix_Chunk *draw;
  Mix_Chunk *promote;
} SoundEffects;

bool init_sound(SoundEffects *sounds);
void play_sound(SoundEffects *sounds, SoundId id);
void free_sound(SoundEffects *sounds);

#endif
