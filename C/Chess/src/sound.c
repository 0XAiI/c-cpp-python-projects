#include <SDL_mixer.h>

#include <stdbool.h>
#include <stdio.h>

#include "../include/sound.h"


static bool sdl_mixer_initialized = false;

/* Load a WAV file, logging an error on failure. */
static Mix_Chunk *load_sound_chunk(const char *path) {
  if (!path) {
    fprintf(stderr, "sound: received NULL chunk path\n");
    return NULL;
  }

  Mix_Chunk *chunk = Mix_LoadWAV(path);
  if (!chunk) {
    fprintf(stderr, "sound: Mix_LoadWAV failed for '%s': %s\n", path,
            Mix_GetError());
  }
  return chunk;
}

bool init_sound(SoundEffects *sounds) {
  if (!sounds) {
    fprintf(stderr, "sound: init_sound received NULL sounds\n");
    return false;
  }

  *sounds = (SoundEffects){0};

  if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) != 0) {
    fprintf(stderr, "sound: Mix_OpenAudio failed: %s\n", Mix_GetError());
    return false;
  }
  sdl_mixer_initialized = true;

  sounds->move = load_sound_chunk("assets/sound/move.wav");
  sounds->capture = load_sound_chunk("assets/sound/capture.wav");
  sounds->check = load_sound_chunk("assets/sound/check.wav");
  sounds->castle = load_sound_chunk("assets/sound/castle.wav");
  sounds->check_mate = load_sound_chunk("assets/sound/checkmate.wav");
  sounds->draw = load_sound_chunk("assets/sound/draw.wav");
  sounds->promote = load_sound_chunk("assets/sound/promote.wav");

  if (!sounds->move || !sounds->capture || !sounds->check || !sounds->castle ||
      !sounds->check_mate || !sounds->draw || !sounds->promote) {
    fprintf(stderr, "sound: one or more sound files failed to load\n");
    free_sound(sounds);
    return false;
  }

  return true;
}

void play_sound(SoundEffects *sounds, SoundId id) {
  if (!sounds) {
    return;
  }

  Mix_Chunk *chunk = NULL;
  switch (id) {
  case SOUND_MOVE:
    chunk = sounds->move;
    break;
  case SOUND_CAPTURE:
    chunk = sounds->capture;
    break;
  case SOUND_CHECK:
    chunk = sounds->check;
    break;
  case SOUND_CHECKMATE:
    chunk = sounds->check_mate;
    break;
  case SOUND_DRAW:
    chunk = sounds->draw;
    break;
  case SOUND_CASTLE:
    chunk = sounds->castle;
    break;
  case SOUND_PROMOTE:
    chunk = sounds->promote;
    break;
  default:
    return;
  }

  if (!chunk) {
    return;
  }

  if (Mix_PlayChannel(-1, chunk, 0) == -1) {
    fprintf(stderr, "sound: Mix_PlayChannel failed: %s\n", Mix_GetError());
  }
}

/* Free chunks and shut down SDL_mixer. */
void free_sound(SoundEffects *sounds) {
  if (!sounds) {
    return;
  }

  if (!sdl_mixer_initialized) {
    return;
  }

  if (sounds->move) {
    Mix_FreeChunk(sounds->move);
  }
  if (sounds->capture) {
    Mix_FreeChunk(sounds->capture);
  }
  if (sounds->check) {
    Mix_FreeChunk(sounds->check);
  }
  if (sounds->check_mate) {
    Mix_FreeChunk(sounds->check_mate);
  }
  if (sounds->castle) {
    Mix_FreeChunk(sounds->castle);
  }
  if (sounds->draw) {
    Mix_FreeChunk(sounds->draw);
  }

  if (sounds->promote) {
    Mix_FreeChunk(sounds->promote);
  }

  *sounds = (SoundEffects){0};

  Mix_CloseAudio();
  Mix_Quit();
  sdl_mixer_initialized = false;
}
