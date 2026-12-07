#pragma once
#include <iostream>
#include <array>
#include <cstddef>


#include "BackGround.hpp"
//#include "Player.hpp"

struct Player {
	float x;
	float y;
	float w;
	float h;
}; // temporaire en attendant de créer une classe Player



inline constexpr int largeurFenetre = 800;
inline constexpr int hauteurFenetre = 600;


struct Game {
    Player player{ 368, 268, 64, 64 };
    BackGround level1;

};

void recommencer(Game& game);
void run(Game& game, float dx, float dy, float secondes, SDL_Renderer& rendu);
bool victoire(const Game& game);