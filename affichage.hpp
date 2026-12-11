#pragma once
#include "Game.hpp"
#include "Entity.h"

void afficherParametre(SDL_Renderer* rendu, Game& game);
bool dessiner(SDL_Renderer* rendu, Game& game, Entity::entityData data, std::array<BackGround::Calque, 10>* calques, Uint64 t, std::vector<Bullet> bulletsData, std::vector<Enemi_basic> Enemi_basicData);
void parallaxe(SDL_Renderer* rendu, BackGround* level1, std::array<BackGround::Calque, 10>* calques, Uint64 t);
