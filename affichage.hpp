#pragma once
#include "Game.hpp"
#include "Entity.h"

void afficherParametre(SDL_Renderer* rendu, Game& game);
bool dessiner(SDL_Renderer* rendu, Game& game, Entity::entityData data, std::vector<BackGround::Calque>* calques, Uint64 t, std::vector<Bullet> bulletsData, std::vector<std::unique_ptr<Enemy>>& EnnemiData);
void parallaxe(SDL_Renderer* rendu, BackGround* level1, std::vector<BackGround::Calque>* calques, Uint64 t);
