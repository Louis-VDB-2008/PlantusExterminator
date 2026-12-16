#include "Game.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <filesystem>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3_image/SDL_image.h>


std::vector<float> get_value(int type) {
	std::vector<float> value;
	switch (type) {
		case 2: {
			return value = { 50.0f, 50.0f, 100.0f, 1.0f, 1.0f };  // width, height, speed, life, damage
		}
		case 3: {
			return value = { 50.0f, 50.0f, 120.0f, 2.0f, 2.0f };
		}
		case 4: {
			return value = { 40.0f, 40.0f, 200.0f, 1.0f, 1.0f };
		}
		case 5: {
			return value = { 10.0f, 70.0f, 50.0f, 6.0f, 1.0f };
		}
		case 6: {
			return value = { 200.0f, 500.0f, 0.0f, 10.0f, 3.0f };
		}
	}
	
	return value = {};
}


int SetEnnemies(Game& game, std::vector<std::vector<float>> coordonnes, int precedant) {
	bool dejaFait = false;
	int dt = 0;
	for (int i = 0; i < coordonnes.size(); i++) {
		float type = coordonnes[i][0];
		float x = coordonnes[i][1];
		float y = coordonnes[i][2];
		float time = coordonnes[i][3];
		const Uint64 maintenant = SDL_GetTicksNS();
		dt = static_cast<int>(game.Time);
		std::vector<float> ennemiValue;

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
			if (type == 6) {
				ennemiValue = get_value(6);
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

std::vector<std::vector<float>> ReadTXT(Game& game, const std::string& path, std::vector<std::vector<float>> coordonnes) {
	std::ifstream file(path);
	if (!file.is_open()) {
		throw std::runtime_error("Impossible d'ouvrir le fichier : " + path);
	}
	std::string b;
	std::string line;
	while (std::getline(file, line)) {
		std::vector<float> coordonne{};
		int z = 0;
		for (int i = 0; i < 4; i++) {
			for (int y = 0; y < 3; y++) {
				char a = line[y + i * 3 + z];
				b += a;
			}
			coordonne.push_back(std::stof(b));
			z++;
			b = "";
		}
		coordonnes.push_back(coordonne);
		game.EnnemiVague += 1;
	}
	return coordonnes;
}

void colisionCheck(Game& game)
{
	for (int i = 0; i < game.bulletsData.size(); i++) {
		if (game.invincible == false) {
			float precedant_life = game.playerData.life;
			game.bulletsData[i].collisionDetection(game.bulletsData[i].data_B, game.playerData);
			game.player.Update(game.playerData);
			if (game.playerData.life < precedant_life) {
				game.invincible = true;
				game.player.cd_invincible = game.Time + 3;
			}
		}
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
			if (game.score == game.EnnemiVague*10) {
				game.prochainNiveau = true;
				game.niveau += 1;
				game.precedant = 0;
				game.Time = 0;
				game.jouable = false;
			}
		}
	}
	if (game.player.isDead) {
		game.gameOver = true;
		game.LoadNiveau = false;
		game.jouable = false;
	}
}

void recommencer(Game& game)
{
	/*game = Game();*/
}

bool Pause(Game& game, SDL_Renderer& rendu, int choix, bool* Choisi)
{
	if (*Choisi == true && choix == 2){ // quiter
		game.continuer = false;
		return false;
	}
	else if (*Choisi == true && choix == 1) // recomencer 
	{
		recommencer(game);
		return true;
		// probleme avec game.TempsPerdu qui est reinitialiser
	}
	else if (*Choisi == true && choix == 0) // coninuer bleu
	{
		return true;
	}
	else if (*Choisi == true && choix == 3) // Paramaetre
	{
		
		const char* chemin = SDL_GetBasePath();
		SDL_Texture* cheminLevel;
		if (chemin) {
			std::filesystem::path racine = std::filesystem::path(chemin)
				.parent_path()  // Retire le '/' final
				.parent_path()  // Retire 'debug'
				.parent_path(); // Retire '64'

			std::filesystem::path cheminComplet = racine / "assets/Parametre.png"; // "/" ajoute entre deux / et permet de lier sans le +
			std::string CheminStr = cheminComplet.string();
			cheminLevel = IMG_LoadTexture(&rendu, CheminStr.c_str());
			const SDL_FRect destination
			{
			   0,
			   0,
			   800,
			   600,
			};
			SDL_RenderTexture(&rendu, cheminLevel, nullptr, &destination);
			SDL_RenderPresent(&rendu);
			bool continuer = false;
			while (!continuer) {
				SDL_Event e;
				while (SDL_PollEvent(&e))
				{
					if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
						e.key.scancode == SDL_SCANCODE_ESCAPE) {
						continuer = true;
					}
				}
			}

		}

		return false;
	}
	return false;
}

void run(Game& game, int dx, int dy, float secondes, SDL_Renderer& rendu, bool* PlayerShoot, bool* EnnemyShoot, std::vector<std::vector<float>> coordonnes)
{
	game.precedant = SetEnnemies(game, coordonnes, game.precedant);
	game.player.Move(secondes, dx, dy, game.playerData);
	
	if (game.player.cd_invincible <= game.Time) {
		game.invincible = false;
	}

	for (int i = 0; i < game.EnnemiData.size(); i++) {
		game.EnnemiData[i]->Move(secondes, 0, 0, game.EnnemiData[i]->data_E);
		if (game.EnnemiData[i]->cd_attak - game.Time <= 0) {
			*EnnemyShoot = true;
			game.EnnemiData[i]->cd_attak += 2;
		}
	}
	if (*PlayerShoot == true)
	{
		Bullet bullet(game.player.shoot(game.playerData));
		game.bulletsData.push_back(bullet);
		*PlayerShoot = false;
		game.playerData.etat = 1;
	}

	if (*EnnemyShoot == true)
	{
		for (int i = 0; i < game.EnnemiData.size(); i++) {
			switch ((int)game.EnnemiData[i]->data_E.type) {
			case 2: {																				//classic shot
				Bullet bullet(game.EnnemiData[i]->shoot(game.EnnemiData[i]->data_E));
				game.bulletsData.push_back(bullet);
				*EnnemyShoot = false;
				break;
			}
			case 3: {																				// Enemi doubleshot's shot
				Bullet bullet(game.EnnemiData[i]->shoot(game.EnnemiData[i]->data_E));
				game.bulletsData.push_back(bullet);
				Bullet bullet2(game.EnnemiData[i]->second_shoot(game.EnnemiData[i]->data_E));
				game.bulletsData.push_back(bullet2);
				*EnnemyShoot = false;
				break;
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
				break;
			}
			case 6: {																				// Boss
				Boss boss(game.EnnemiData[i]->data_E);
				game.bulletsData = boss.Attaque(game.EnnemiData[i]->data_E, game.playerData, game.bulletsData);
				}
				*EnnemyShoot = false;
				break;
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
	if (game.niveau == 3) {
		return true;
	}
	return false;
}




// appeler ennemis.shoot avec un timer
// assets pour player ennemi; zombies avec hélice, liane pour tenir la plante 