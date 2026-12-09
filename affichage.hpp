#pragma once
#include "Game.hpp"
#include "Entity.h"

bool dessiner(SDL_Renderer* rendu, Game& game, Entity::entityData data, std::array<BackGround::Calque, 10>* calques, Uint64 t, std::vector<Entity::entityData> bulletsData);
void parallaxe(SDL_Renderer* rendu, BackGround* level1, std::array<BackGround::Calque, 10>* calques, Uint64 t);