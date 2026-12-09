#pragma once
#include <iostream>
#include <array>
#include <cstddef>


#include "BackGround.hpp"
#include "Player.h"
#include "Bullet.h"



inline constexpr int largeurFenetre = 800;
inline constexpr int hauteurFenetre = 600;


struct Game {
    Player player;
    Entity::entityData playerData = player.initializePlayer(368, 268, 64, 64, 240.0f, 100, 10);
    BackGround level;
    std::vector < Bullet > bulletsData{};
    int niveau = 1;

};

void recommencer(Game& game);
void run(Game& game, float dx, float dy, float secondes, SDL_Renderer& rendu, bool* PlayerShoot);
bool victoire(const Game& game);