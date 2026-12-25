#pragma once
#include <SDL.h>
#include "rsdk-driver.h"

#define ENGINE_ID(n) mania_engine_##n
#define ENGINE_NAME(n) ENGINE_ID(n)

/* Shared by the adapter, the audio/clock hooks and each engine instance. */
#define MANIA_API(X) \
    X(void, set_button, (int index, int down), (index, down)) \
    X(int, dev_menu, (void), ()) \
    X(int, players, (void), ()) \
    X(void, frame, (int render), (render)) \
    X(const uint32_t *, video, (int *w, int *h), (w, h)) \
    X(const int16_t *, audio, (int *samples), (samples)) \
    X(int, input_was_read, (void), ()) \
    X(uint64_t, frames, (void), ()) \
    X(int, domain_count, (void), ()) \
    X(const char *, domain_name, (int i), (i)) \
    X(uint8_t *, domain_ptr, (int i), (i)) \
    X(int64_t, domain_size, (int i), (i)) \
    X(int, domain_writable, (int i), (i)) \
    X(const char *, game_properties, (void), ()) \
    X(uint64_t, clock_us, (void), ()) \
    X(long, random_seed, (void), ()) \
    X(void, audio_open, (SDL_AudioCallback cb, void *user), (cb, user))
struct mania_engine {
	int (*init)(const struct rsdk_settings *, char *, int);
#define FIELD(result, name, args, call) result (*name) args;
	MANIA_API(FIELD)
#undef FIELD
};
extern const struct mania_engine mania_engine_1, mania_engine_2, mania_engine_3;
