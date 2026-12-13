#pragma once
#include <iostream>
#include <array>
#include <cstddef>
#include <memory>


#include "BackGround.hpp"
#include "Player.h"
#include "Bullet.h"
#include "Enemi_basic.h"
#include "Enemi_doubleShot.h"



inline constexpr int largeurFenetre = 800;
inline constexpr int hauteurFenetre = 600;


struct Game {
    Player player;
    Entity::entityData playerData = player.initializePlayer(368, 268, 64, 64, 240.0f, 1, 10); // x, y, w, h, speed, life, damage
    BackGround level;
    std::vector < Bullet > bulletsData{};
    std::vector<std::unique_ptr<Enemy>> EnnemiData{};
    //std::vector<Enemy*> EnnemiData{};
/*    std::vector < Enemi_basic > Enemi_basicData{};
    std::vector < Enemi_doubleShot > Enemi_doubleShotData{};*/
    int niveau = 1;
    bool prochainNiveau = true;
    bool gameOver = false;
    int score = 0;
    int precedant = 0;
    float TempsPerdu = 0;
};

void recommencer(Game& game);
bool Pause(Game& game, SDL_Renderer& rendu);
void run(Game& game, float dx, float dy, float secondes, SDL_Renderer& rendu, bool* PlayerShoot, bool* EnnemyShoot, std::vector<std::vector<int>> coordonnes);
int SetEnnemies(Game& game, std::vector<std::vector<int>> coordonnes, int precedant);
bool victoire(const Game& game);
std::vector<std::vector<int>> ReadTXT(Game& game, const std::string& path, std::vector<std::vector<int>> coordonnes);
void colisionCheck(Game& game);