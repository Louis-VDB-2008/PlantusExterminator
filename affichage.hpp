#pragma once
#include "Game.hpp"
#include "Entity.h"

bool dessiner(SDL_Renderer* rendu, Game& game, Entity::entityData data, std::array<BackGround::Calque, 10>* calques);
int parallaxe(SDL_Renderer* rendu, int* posx, BackGround* level1, std::array<BackGround::Calque, 10>* calques);