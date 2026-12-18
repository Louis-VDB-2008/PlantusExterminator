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
#include "Enemi_fastShot.h"
#include "Boss.h"
#include "Audio.h"



inline constexpr int largeurFenetre = 800;
inline constexpr int hauteurFenetre = 600;

enum SoundType
{
    BOSS_DEATH,
    BOSS_HIT,
    PLAYER_DEATH,
    PLAYER_HIT,
    ENEMI_DEATH,
    ENEMI_HIT,
    SOUND_COUNT
};

using SoundArray = std::array<Audio, SOUND_COUNT>; // tablea d'audio avec comme nom SoundArray

struct Game {
    Player player;
    Entity::entityData playerData = player.initializePlayer(368, 268, 64, 64, 240.0f, 100, 50); // x, y, w, h, speed, life, damage
    BackGround level;
    std::vector < Bullet > bulletsData{};
    std::vector<std::unique_ptr<Enemy>> EnnemiData{};
    int niveau = 1;
    bool prochainNiveau = true;
    bool gameOver = false;
    int score = 0;
    int precedant = 0;
    float Time = 0;
    bool LoadNiveau = false;
    bool jouable = true;
    bool continuer = true;
    int EnnemiVague = 0;
    bool invincible = false;
};

void recommencer(Game& game);
bool Pause(Game& game, SDL_Renderer& rendu, int choix, bool* Choisi);
void run(Game& game, int dx, int dy, float secondes, SDL_Renderer& rendu, bool* PlayerShoot, bool* EnnemyShoot, std::vector<std::vector<float>> coordonnes, SoundArray& Songs);
int SetEnnemies(Game& game, std::vector<std::vector<float>> coordonnes, int precedant);
bool victoire(const Game& game);
std::vector<std::vector<float>> ReadTXT(Game& game, const std::string& path, std::vector<std::vector<float>> coordonnes);
std::vector<float> get_value(int type);
void colisionCheck(Game& game, SoundArray& Songs);