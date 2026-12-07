#pragma once
#include "Game.hpp"

bool dessiner(SDL_Renderer* rendu, Game& game);
int parallaxe(SDL_Renderer* rendu, float* posx, BackGround* level1);