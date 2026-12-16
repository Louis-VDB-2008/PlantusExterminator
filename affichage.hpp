#pragma once
#include "Game.hpp"
#include "Entity.h"
#include "Assets.h"

void afficherParametre(SDL_Renderer* rendu, Game& game);
bool dessiner(SDL_Renderer* rendu, Game& game, std::vector<BackGround::Calque>* calques, Assets& assets, int choix);
void parallaxe(SDL_Renderer* rendu, BackGround* level1, std::vector<BackGround::Calque>* calques);
