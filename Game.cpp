#include "Game.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <SDL3/SDL_timer.h>


std::vector<int> get_value(int type) {
	switch (type) {
		case 2: {
			std::vector<int> value = { 50, 50, 100, 1, 1 };  // width, height, speed, life, damage
			return value;
		}
		case 3: {
			std::vector<int> value = { 50, 50, 120, 2, 2 };
			return value;
		}
		case 4: {
			std::vector<int> value = { 40, 40, 200, 1, 1 };
			return value;
		}
		case 5: {
			std::vector<int> value = { 10, 70, 50, 6, 1 };
			return value;
		}
	}
}


int SetEnnemies(Game& game, std::vector<std::vector<int>> coordonnes, int precedant) {
	bool dejaFait = false;
	int dt = 0;
	for (int i = 0; i < coordonnes.size(); i++) {
		int type = coordonnes[i][0];
		int x = coordonnes[i][1];
		int y = coordonnes[i][2];
		int time = coordonnes[i][3];
		const Uint64 maintenant = SDL_GetTicksNS();
		dt = game.Time;
		std::vector<int> ennemiValue;

		if (dt == time && (precedant-dt)<0) {
			//type 2 = basic, type 3 = doubleShot, 4 = fastShot
			if (type == 2) {
				ennemiValue = get_value(2);
				Entity::entityData dataEnemi = { x, y, ennemiValue[0], ennemiValue[1], ennemiValue[2], ennemiValue[3], ennemiValue[4], type };
				game.EnnemiData.push_back(std::make_unique<Enemi_basic>(dataEnemi));
			}
			if (type == 3) {
				ennemiValue = get_value(3);
				Entity::entityData dataEnemi = { x, y, ennemiValue[0], ennemiValue[1], ennemiValue[2], ennemiValue[3], ennemiValue[4], type };
				game.EnnemiData.push_back(std::make_unique<Enemi_doubleShot>(dataEnemi));
			}
			if (type == 4) {
				ennemiValue = get_value(4);
				Entity::entityData dataEnemi = { x, y, ennemiValue[0], ennemiValue[1], ennemiValue[2], ennemiValue[3], ennemiValue[4], type };
				game.EnnemiData.push_back(std::make_unique<Enemi_fastShot>(dataEnemi));
			}
			dejaFait = true;
		}
	}
	if (dejaFait == true) {
		return dt;
	}
	else {
		return precedant;
	}
}

std::vector<std::vector<int>> ReadTXT(Game& game, const std::string& path, std::vector<std::vector<int>> coordonnes) {
	std::ifstream file(path);
	if (!file.is_open()) {
		throw std::runtime_error("Impossible d'ouvrir le fichier : " + path);
	}
	std::string b;
	std::string line;
	while (std::getline(file, line)) {
		std::vector<int> coordonne{};
		int z = 0;
		for (int i = 0; i < 4; i++) {
			for (int y = 0; y < 3; y++) {
				char a = line[y + i * 3 + z];
				b += a;
			}
			coordonne.push_back(std::stoi(b));
			z++;
			b = "";
		}
		coordonnes.push_back(coordonne);
	}
	return coordonnes;
}

void colisionCheck(Game& game)
{
	for (int i = 0; i < game.bulletsData.size(); i++) {
		game.bulletsData[i].collisionDetection(game.bulletsData[i].data_B, game.playerData);
		game.player.Update(game.playerData);
		for (int y = 0; y < game.EnnemiData.size(); y++) {
			game.bulletsData[i].collisionDetection(game.bulletsData[i].data_B, game.EnnemiData[y]->data_E);
			game.EnnemiData[y]->Update(game.EnnemiData[y]->data_E);
		}
	}
	for (int i = 0; i < game.bulletsData.size(); i++) {
		if (!game.bulletsData[i].isAlive) {
			game.bulletsData.erase(game.bulletsData.begin() + i);
		}
	}
	for (int i = 0; i < game.EnnemiData.size(); i++) {
		if (game.EnnemiData[i]->enemyDead) {
			game.EnnemiData.erase(game.EnnemiData.begin() + i);
			game.score += 10;
			if (game.score == 30) {
				game.prochainNiveau = true;
				game.niveau += 1;
			}
		}
	}
	if (game.player.isDead) {
		game.gameOver = true;
	}
}

void recommencer(Game& game)
{
	game = Game();
}

bool Pause(Game& game, SDL_Renderer& rendu)
{

	SDL_Event e;
	bool Choisi = false;
	float choix = 0;
	while (Choisi == false)
	{

		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_EVENT_QUIT) {
				return false;
			}
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
				e.key.scancode == SDL_SCANCODE_SPACE) {
				Choisi = true;
			}
		}
		const bool* touches = SDL_GetKeyboardState(nullptr);
		if (touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT] != 0) {
			choix = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
		}
		if (touches[SDL_SCANCODE_DOWN]) {
			choix = 0;
		}

		if (Choisi == true && choix > 1)
		{
			return true;
		}
		else if (Choisi == true && choix == 0)
		{
			recommencer(game);
			return true;
			// probleme avec game.TempsPerdu qui est reinitialiser
		}
		else if (Choisi == true && choix < 1)
		{
			return false;
		}


		SDL_SetRenderDrawColor(&rendu, (choix <0 ? 255 : 0), 0, (choix > 0 ? 255 : 0), 255);
		SDL_RenderClear(&rendu);
		SDL_RenderPresent(&rendu);
		SDL_Delay(16);
		game.Time -= 0.016;
	}
}

void run(Game& game, float dx, float dy, float secondes, SDL_Renderer& rendu, bool* PlayerShoot, bool* EnnemyShoot, std::vector<std::vector<int>> coordonnes)
{
	game.precedant = SetEnnemies(game, coordonnes, game.precedant);
	game.player.Move(secondes, dx, dy, game.playerData);
	
	for (int i = 0; i < game.EnnemiData.size(); i++) {
		game.EnnemiData[i]->Move(secondes, 0, 0, game.EnnemiData[i]->data_E);
		if (game.EnnemiData[i]->cd_attak - game.Time == 0) {
			*EnnemyShoot = true;
			game.EnnemiData[i]->cd_attak += 2;
		}
	}
	if (*PlayerShoot == true)
	{
		Bullet bullet(game.player.shoot(game.playerData));
		game.bulletsData.push_back(bullet);
		*PlayerShoot = false;
	}

	if (*EnnemyShoot == true)
	{
		for (int i = 0; i < game.EnnemiData.size(); i++) {
			switch (game.EnnemiData[i]->data_E.type) {
			case 2: {																				//classic shot
				Bullet bullet(game.EnnemiData[i]->shoot(game.EnnemiData[i]->data_E));
				game.bulletsData.push_back(bullet);
				*EnnemyShoot = false;
			}
			case 3: {																				// Enemi doubleshot's shot
				Bullet bullet(game.EnnemiData[i]->shoot(game.EnnemiData[i]->data_E));
				game.bulletsData.push_back(bullet);
				Bullet bullet2(game.EnnemiData[i]->second_shoot(game.EnnemiData[i]->data_E));
				game.bulletsData.push_back(bullet2);
				*EnnemyShoot = false;
			}
			case 4: {																				// Enemi_fastShot
				for (int nb = 0; nb < 5; nb++) {
					int delta = 50;
					while (delta > 0) {
						delta -= 1;
					}
					Bullet bullet(game.EnnemiData[i]->shoot(game.EnnemiData[i]->data_E));
					game.bulletsData.push_back(bullet);
				}
				*EnnemyShoot = false;
			}
			}
		}
	}

	for (int i = 0; i < game.bulletsData.size(); i++)
	{
 		game.bulletsData[i].Move(secondes, dx, dy, game.bulletsData[i].data_B);
		game.bulletsData[i].Update(game.bulletsData[i].data_B);
	}
	for (int i = 0; i < game.bulletsData.size(); i++) {
		if (!game.bulletsData[i].isAlive) {
			game.bulletsData.erase(game.bulletsData.begin() + i);
		}
	}
	colisionCheck(game);
}
bool victoire(const Game& game)
{
	return false;
}




// appeler ennemis.shoot avec un timer
// assets pour player ennemi; zombies avec hélice, liane pour tenir la plante 