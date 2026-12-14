#include "Assets.h"
#include <SDL3/SDL_filesystem.h>
#include <SDL3_image/SDL_image.h>
#include <filesystem>

bool Assets::ChargerNiveau(SDL_Renderer* rendu, Assets& assets, Game& game) {
	int niveaux = game.niveau;
	for (int i = 0; i < assets.niveau.size(); ++i) {
		SDL_DestroyTexture((assets.niveau)[i].texture);
	}
	assets.niveau.clear();
	int a = 3;
	switch (niveaux)
	{
	case 0: {
		// Asset menu;
		break;
	}
	case 1: {
		assets.niveau.push_back(BackGround::Calque{ "2.9.png", 0.2 });
		assets.niveau.push_back(BackGround::Calque{ "2.8.png", 0.3 });
		assets.niveau.push_back(BackGround::Calque{ "2.7.png", 0.3 });
		assets.niveau.push_back(BackGround::Calque{ "2.6.png", 0.3 });
		assets.niveau.push_back(BackGround::Calque{ "2.5.png", 0.3 });
		assets.niveau.push_back(BackGround::Calque{ "2.4.png", 0.3 });
		assets.niveau.push_back(BackGround::Calque{ "2.3.png", 0.3 });
		assets.niveau.push_back(BackGround::Calque{ "2.2.png", 0.3 });
		assets.niveau.push_back(BackGround::Calque{ "2.1.png", 0.3 });
		break;
	}
	case 2: {
		break;
	}
	case 10: {
		// Asset Game Over;
	}
	}

	const char* chemin = SDL_GetBasePath();
	if (!chemin) {
		SDL_Log("Chemin de base : %s", SDL_GetError());
	}

	for (auto& calque : assets.niveau) {
		std::string cheminComplet = std::string(chemin) + "/assets/" + calque.fichier;
		calque.texture = IMG_LoadTexture(rendu, cheminComplet.c_str());
		if (!calque.texture) {
			std::cerr << "Erreur lors du chargement de l'image : " << SDL_GetError() << std::endl;
		}
	}
	if (niveaux != 10 && niveaux != 0) {
		return true;
	}
	else return false;
}

bool Assets::ChargerAssets(SDL_Renderer* rendu, Assets& assets)
{
	std::vector<std::vector<SDL_Texture*>> PlayerAsset;
	std::vector<SDL_Texture*> PlayerIdle;
	std::vector<SDL_Texture*> PlayerAttack;
	std::vector<SDL_Texture*> PlayerHurt;
	std::vector<SDL_Texture*> PlayerDead;
	const char* chemin = SDL_GetBasePath();
	std::string cheminSPecial;
	std::array<std::string, 6> type = { "Player", "Enemi_basic", "Enemi_doubleShot", "Enemi_fastShot", "Enemi_Tank", "Boss"};
	if (chemin) {
		for (auto const& dir_entry : std::filesystem::directory_iterator{ chemin })
			std::cout << dir_entry.path() << '\n';
		for (int i = 0; i < 12; i++) {
			cheminSPecial = "/assets/" + type[0] +  "/01-Idle/" + type[0] +  "_Idle_";
			const std::string  cheminComplet = chemin + cheminSPecial + (std::to_string(i) + ".txt");
			SDL_Texture* image = IMG_LoadTexture(rendu, cheminComplet.c_str());
			if (!image) SDL_Log("Chargement de %s : %s", cheminComplet.c_str(), SDL_GetError());
			PlayerIdle.push_back(image);
		}
		PlayerAsset.push_back(PlayerIdle);

		for (int i = 0; i < 8; i++) {
			cheminSPecial = "/assets/Player/02-Attack/Player_Attack_";
			const std::string  cheminComplet = chemin + cheminSPecial + (std::to_string(i) + ".txt");
			SDL_Texture* image = IMG_LoadTexture(rendu, cheminComplet.c_str());
			if (!image) SDL_Log("Chargement de %s : %s", cheminComplet.c_str(), SDL_GetError());
			PlayerAttack.push_back(image);
		}
		PlayerAsset.push_back(PlayerIdle);

		for (int i = 0; i < 10; i++) {
			cheminSPecial = "/assets/Player/03-Hurt/Player_Hurt_";
			const std::string  cheminComplet = chemin + cheminSPecial + (std::to_string(i) + ".txt");
			SDL_Texture* image = IMG_LoadTexture(rendu, cheminComplet.c_str());
			if (!image) SDL_Log("Chargement de %s : %s", cheminComplet.c_str(), SDL_GetError());
			PlayerAttack.push_back(image);
		}
		PlayerAsset.push_back(PlayerHurt);

		for (int i = 0; i < 10; i++) {
			cheminSPecial = "/assets/Player/04-Dead/Player_Dead_";
			const std::string  cheminComplet = chemin + cheminSPecial + (std::to_string(i) + ".txt");
			SDL_Texture* image = IMG_LoadTexture(rendu, cheminComplet.c_str());
			if (!image) SDL_Log("Chargement de %s : %s", cheminComplet.c_str(), SDL_GetError());
			PlayerAttack.push_back(image);
		}
		PlayerAsset.push_back(PlayerDead);

		assets.texture->push_back(PlayerAsset);
	}
	return true;
}
