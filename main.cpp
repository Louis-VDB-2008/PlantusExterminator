#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <cmath>
#include <string>
#include <algorithm>
#include <filesystem>

#include "affichage.hpp"
#include "Assets.h"



//bool ChargerNiveau(SDL_Renderer* rendu, std::vector <BackGround::Calque>* niveau, Game& game) {
//	int niveaux = game.niveau;
//	for (int i = 0; i < niveau->size(); ++i) {
//		SDL_DestroyTexture((*niveau)[i].texture);
//	}
//	niveau->clear();
//
//	int a = 3;
//	switch (niveaux)
//	{
//	case 0: {
//		// Asset menu;
//		break;
//	}
//	case 1: {
//		niveau->push_back(BackGround::Calque{ "2.9.png", 0.2 });
//		niveau->push_back(BackGround::Calque{ "2.8.png", 0.3 });
//		niveau->push_back(BackGround::Calque{ "2.7.png", 0.3 });
//		niveau->push_back(BackGround::Calque{ "2.6.png", 0.3 });
//		niveau->push_back(BackGround::Calque{ "2.5.png", 0.3 });
//		niveau->push_back(BackGround::Calque{ "2.4.png", 0.3 });
//		niveau->push_back(BackGround::Calque{ "2.3.png", 0.3 });
//		niveau->push_back(BackGround::Calque{ "2.2.png", 0.3 });
//		niveau->push_back(BackGround::Calque{ "2.1.png", 0.3 });
//		break;
//	}
//	case 2: {
//		break;
//	}
//	case 10: {
//		// Asset Game Over;
//	}
//	}
//
//	const char* chemin = SDL_GetBasePath();
//	if (!chemin) {
//		SDL_Log("Chemin de base : %s", SDL_GetError());
//	}
//
//	for (auto& calque : *niveau) {
//		std::string cheminComplet = std::string(chemin) + "/assets/" + calque.fichier;
//		calque.texture = IMG_LoadTexture(rendu, cheminComplet.c_str());
//		if (!calque.texture) {
//			std::cerr << "Erreur lors du chargement de l'image : " << SDL_GetError() << std::endl;
//		}
//	}
//	if (niveaux != 10 && niveaux != 0) {
//		return true;
//	}
//	else return false;
//}


int main()
{
	constexpr double windowWidth = 800.0;
	constexpr double windowHeight = 600.0;

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_Log("Initialisation : %s", SDL_GetError());
		return 1;
	}

	SDL_Window* fenetre = nullptr;
	SDL_Renderer* rendu = nullptr;

	if (!SDL_CreateWindowAndRenderer("Game", windowWidth, windowHeight, 0, &fenetre, &rendu)) {
		SDL_Log("Creation de la fenetre : %s", SDL_GetError());
		SDL_Quit();
		return 1;
	}

	Uint64 precedent = SDL_GetTicksNS();
	Game game;
	Assets assets{};


	std::vector<std::vector<int>> coordonnes;
	const char* chemin = SDL_GetBasePath();
	std::string cheminLevel;
	if (chemin) {
		std::filesystem::path racine = std::filesystem::path(chemin)
			.parent_path()  // Retire le '/' final
			.parent_path()  // Retire 'debug'
			.parent_path(); // Retire '64'

		std::filesystem::path cheminComplet = racine / "Level" / (std::to_string(1) + ".txt"); // "/" ajoute entre deux / et permet de lier sans le +
		 cheminLevel = cheminComplet.string(); // to string
	}
	coordonnes = ReadTXT(game, cheminLevel, coordonnes);

	bool continuer = true;
	bool PlayerShoot = false;
	bool EnnemyShoot = false;
	bool jouable = true;
	bool pause = false;
	bool LoadNiveau = true;
	bool quiter = false;
	while (continuer) {
		SDL_Event e;
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_EVENT_QUIT) {
				continuer = false;
			}
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
				e.key.scancode == SDL_SCANCODE_SPACE) {
				PlayerShoot = true;
			}
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
				e.key.scancode == SDL_SCANCODE_A) {
				EnnemyShoot = true;
			}
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
				e.key.scancode == SDL_SCANCODE_ESCAPE) {
				pause = true;
				jouable = false;
			}
		}
		if (!continuer) break;

		if (game.prochainNiveau == true) {
			LoadNiveau = true;
			game.prochainNiveau = false;
		}

		if (LoadNiveau)
		{
			if (!assets.ChargerNiveau(rendu, assets, game))
			{
				jouable = false;
			}
			LoadNiveau = false;
		}

		const Uint64 maintenant = SDL_GetTicksNS();
		const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
		precedent = maintenant;
		const bool* touches = SDL_GetKeyboardState(nullptr);
		float dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
		const float dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];
		if (jouable == true) {
			run(game, dx, dy, dt, *rendu, &PlayerShoot, &EnnemyShoot, coordonnes);
			if (!dessiner(rendu, game, game.playerData, &assets.niveau, maintenant, game.bulletsData, game.EnnemiData)) {
				SDL_Log("Dessin : %s", SDL_GetError());
				break;
			}
		}
		else if (pause == true) {
			if (!Pause(game, *rendu)) {
				continuer = false;
			}
			pause = false;
			jouable = true;
		}
		if (game.gameOver) {
			//ChargerNiveau(rendu, &niveau, 10);
			SDL_DestroyRenderer(rendu);
			SDL_Renderer* renduGameOver = nullptr;
			SDL_SetRenderDrawColor(renduGameOver, 255, 255, 255, 255);
			if (!SDL_CreateWindowAndRenderer("Game Over", windowWidth, windowHeight, 0, &fenetre, &renduGameOver)) {
				SDL_Log("Creation de la fenetre : %s", SDL_GetError());
				SDL_Quit();
				return 1;
			}
			SDL_SetRenderDrawColor(renduGameOver, 255, 0, 0, 255);
			SDL_FRect zone = { 420.0f, 320.0f, 300, 400 };
			SDL_RenderDebugText(renduGameOver, zone.x, zone.y, "Game Over");

			SDL_RenderPresent(renduGameOver);
			SDL_Delay(1000000000000);
		}
		SDL_Delay(16);
		game.Time += 0.016;
	}
	SDL_DestroyRenderer(rendu);
	SDL_DestroyWindow(fenetre);
	SDL_Quit();

	for (int i = 0; i < assets.niveau.size(); ++i) {
		SDL_DestroyTexture(assets.niveau[i].texture);

	}
	return 0;
}
