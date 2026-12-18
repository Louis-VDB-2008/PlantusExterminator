#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <cmath>
#include <string>
#include <algorithm>
#include <filesystem>

#include "affichage.hpp"
#include "Assets.h"
#include "Audio.h"

int main()
{
	constexpr int windowWidth = 800;
	constexpr int windowHeight = 600;

	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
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

	assets.ChargerAssets(rendu, assets);


	std::vector<std::vector<float>> coordonnes;

	const char* chemin = SDL_GetBasePath();

	SoundArray Songs;

	if (chemin)
	{
		std::filesystem::path racine = std::filesystem::path(chemin)
			.parent_path()
			.parent_path()
			.parent_path();
		Songs[BOSS_DEATH].Load(racine / "assets/Sounds/Boss_death.wav");
		Songs[BOSS_HIT].Load(racine / "assets/Sounds/Boss_hit.wav");

		Songs[PLAYER_DEATH].Load(racine / "assets/Sounds/Player_death.wav");
		Songs[PLAYER_HIT].Load(racine / "assets/Sounds/Player_hit.wav");

		Songs[ENEMI_DEATH].Load(racine / "assets/Sounds/Enemi_death.wav");
		Songs[ENEMI_HIT].Load(racine / "assets/Sounds/Enemi_hit.wav");
	}

	bool PlayerShoot = false;
	bool EnnemyShoot = false;
	bool pause = true;
	game.jouable = false;
	bool quiter = false;
	int choix = 0;
	bool Choisi = false;

	while (game.continuer) {
		SDL_Event e;
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_EVENT_QUIT) {
				game.continuer = false;
			}
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
				e.key.scancode == SDL_SCANCODE_SPACE) {
				PlayerShoot = true;
			}
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
				e.key.scancode == SDL_SCANCODE_RETURN) {
				if (!game.jouable) Choisi = true;
			}
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
				e.key.scancode == SDL_SCANCODE_A) {
				EnnemyShoot = true;
			}
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
				e.key.scancode == SDL_SCANCODE_ESCAPE) {
				pause = true;
				game.jouable = false;
				game.LoadNiveau = false;
			}
		}
		if (!game.continuer) break;

		if (game.prochainNiveau == true) {
			game.LoadNiveau = true;
			game.prochainNiveau = false;
		}

		if (game.LoadNiveau && victoire(game) == false)
		{
			std::string cheminLevel;
			if (chemin) {
				std::filesystem::path racine = std::filesystem::path(chemin)
					.parent_path()  // Retire le '/' final
					.parent_path()  // Retire 'debug'
					.parent_path(); // Retire '64'

				std::filesystem::path cheminComplet = racine / "Level" / (std::to_string(game.niveau) + ".txt"); // "/" ajoute entre deux / et permet de lier sans le +
				cheminLevel = cheminComplet.string(); // to string
			}
			coordonnes.clear();
  			coordonnes = ReadTXT(game, cheminLevel, coordonnes);
			if (!assets.ChargerNiveau(rendu, assets, game.niveau))
			{
				game.jouable = false;
			}
			if (!pause) game.jouable = true;
			game.LoadNiveau = false;
		}

		const Uint64 maintenant = SDL_GetTicksNS();
		const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
		precedent = maintenant;
		const bool* touches = SDL_GetKeyboardState(nullptr);

		int dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
		int dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];

		if (game.jouable == false) {
			if (touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT] != 0) {
				choix += touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
				if (choix > 3) choix = 3;
				if (choix < 0) choix = 0;
				SDL_Delay(100);
			}
		}
		
		if (game.jouable == true) run(game, dx, dy, dt, *rendu, &PlayerShoot, &EnnemyShoot, coordonnes, Songs);
		else if (pause == true) {
			if (game.LoadNiveau == false) assets.ChargerNiveau(rendu, assets, 0);
			if (Pause(game, *rendu, choix, &Choisi)) {
				pause = false;
				game.jouable = true;
				assets.ChargerNiveau(rendu, assets, game.niveau);
			}
			Choisi = false;
		}
		else if (victoire(game)) {
			if (game.LoadNiveau == true) assets.ChargerNiveau(rendu, assets, 5);
			game.LoadNiveau == false;
			pause = true;
		}
		else if (game.gameOver) {
			if (game.LoadNiveau == false) assets.ChargerNiveau(rendu, assets, 10);
			pause = true;
		}


		if (!dessiner(rendu, game, &assets.niveau, assets, choix)) {
			SDL_Log("Dessin : %s", SDL_GetError());
			break;
		}

		for (int i = 0; i < Songs.size(); i++) {
			Songs[i].Update();
		}

		SDL_Delay(16);
		if (game.jouable) {
			game.Time += 0.016f;
			game.playerData.timer += 0.016f;
			for (int i = 0; i < game.EnnemiData.size(); i++) {
				game.EnnemiData[i]->data_E.timer += 0.016f;
			}
		}
	}
	SDL_DestroyRenderer(rendu);
	SDL_DestroyWindow(fenetre);
	for (int i = 0; i < Songs.size(); i++)
	{
		Songs[i].Stop();
	}
	SDL_Quit();

	for (int i = 0; i < assets.niveau.size(); ++i) {
		SDL_DestroyTexture(assets.niveau[i].texture);
	}
	for (int a = 0; a < assets.texture.size(); a++) {
		for (int b = 0; b < assets.texture[a].size(); b++) {
			for (int c = 0; c < assets.texture[a][b].size(); c++) {
				SDL_DestroyTexture(assets.texture[a][b][c]);
			}
		}
	}
	return 0;
}
