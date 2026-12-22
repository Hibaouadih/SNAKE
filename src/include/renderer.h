#ifndef RENDERER_H
#define RENDERER_H

#include <SDL.h>
#include "game.h"

void renderer_draw(SDL_Renderer *renderer, const Game *game, uint32_t now);

#endif
