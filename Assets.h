#pragma once
#include <vector>

#include "BackGround.hpp"
#include "Game.hpp"


class Assets
{
public:
	bool ChargerNiveau(SDL_Renderer* rendu, Assets& assets, int niveaux);
	bool ChargerAssets(SDL_Renderer* rendu, Assets& assets);
	
	std::vector <BackGround::Calque> niveau;
	std::vector <std::array<std::vector<SDL_Texture*> , 4>> texture;
	// 0 = Player; 1 = Enemi_basic; 2 = Enemi_doubleShot ; 3 = Ennemi_fastShot ; 4 = Ennemi_Tank ; 5 = Boss ; 6 = BulletPlayer; 7 = BulletEnnemi; 8 = Button; 9 = boss life bar
};

