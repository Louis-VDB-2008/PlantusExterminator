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
			std::vector<int> value = { 50, 50, 120, 2, 1 };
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
		dt = (maintenant/ 1.0e9f);
		std::vector<int> ennemiValue;

		if (dt == time && (precedant-dt)<0) {
			//type 2 = basic, type 3 = doubleShot
			if (type == 2) {
				ennemiValue = get_value(2);
				Entity::entityData dataEnemi = { x, y, ennemiValue[0], ennemiValue[1], ennemiValue[2], ennemiValue[3], ennemiValue[4], type };
				Enemi_basic basic(dataEnemi);

				game.Enemi_basicData.push_back(basic);
				dejaFait = true;
			}
			if (type == 3) {
				ennemiValue = get_value(3);
				Entity::entityData dataEnemi = { x, y, ennemiValue[0], ennemiValue[1], ennemiValue[2], ennemiValue[3], ennemiValue[4], type };
				Enemi_doubleShot doubleShot(dataEnemi);

				game.Enemi_doubleShotData.push_back(doubleShot);
				dejaFait = true;
			}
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
		for (int y = 0; y < game.Enemi_basicData.size(); y++) {
			game.bulletsData[i].collisionDetection(game.bulletsData[i].data_B, game.Enemi_basicData[y].data_E);
			game.Enemi_basicData[y].Update(game.Enemi_basicData[y].data_E);
		}
		for (int z = 0; z < game.Enemi_doubleShotData.size(); z++) {
			game.bulletsData[i].collisionDetection(game.bulletsData[i].data_B, game.Enemi_doubleShotData[z].data_E);
			game.Enemi_doubleShotData[z].Update(game.Enemi_doubleShotData[z].data_E);
		}
	}
	for (int i = 0; i < game.bulletsData.size(); i++) {
		if (!game.bulletsData[i].isAlive) {
			game.bulletsData.erase(game.bulletsData.begin() + i);
		}
	}
	for (int i = 0; i < game.Enemi_basicData.size(); i++) {
		if (game.Enemi_basicData[i].enemyDead) {
			game.Enemi_basicData.erase(game.Enemi_basicData.begin() + i);
			game.score += 10;
		}
	}
	for (int i = 0; i < game.Enemi_doubleShotData.size(); i++) {
		if (game.Enemi_doubleShotData[i].enemyDead) {
			game.Enemi_doubleShotData.erase(game.Enemi_doubleShotData.begin() + i);
			game.score += 10;
		}
	}
	if (game.player.isDead) {
		game.gameOver = true;
	}
}

void recommencer(Game& game)
{
}

void run(Game& game, float dx, float dy, float secondes, SDL_Renderer& rendu, bool* PlayerShoot, bool* EnnemyShoot, std::vector<std::vector<int>> coordonnes)
{
	game.precedant = SetEnnemies(game, coordonnes, game.precedant);
	game.player.Move(secondes, dx, dy, game.playerData);
	
	for (int i = 0; i < game.Enemi_basicData.size(); i++) {
		game.Enemi_basicData[i].Move(secondes, 0, 0, game.Enemi_basicData[i].data_E);
	}
	if (*PlayerShoot == true)
	{
		Bullet bullet(game.player.shoot(game.playerData));
		game.bulletsData.push_back(bullet);
		*PlayerShoot = false;
	}

	if (*EnnemyShoot == true)
	{
		for (int i = 0; i < game.Enemi_basicData.size(); i++) {
			Bullet bullet(game.Enemi_basicData[i].shoot(game.Enemi_basicData[i].data_E));
			game.bulletsData.push_back(bullet);
			*EnnemyShoot = false;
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