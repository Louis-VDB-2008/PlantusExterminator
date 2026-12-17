#include "Assets.h"
#include <SDL3/SDL_filesystem.h>
#include <SDL3_image/SDL_image.h>
#include <filesystem>

bool Assets::ChargerNiveau(SDL_Renderer* rendu, Assets& assets, int niveaux) {
	for (int i = 0; i < assets.niveau.size(); ++i) {
		SDL_DestroyTexture((assets.niveau)[i].texture);
	}
	assets.niveau.clear();
	int a = 3;
	switch (niveaux){
	case 0: {
		assets.niveau.push_back(BackGround::Calque{ "0.1.png", 0.0f });
		break;
	}
	case 1: {
		assets.niveau.push_back(BackGround::Calque{ "1.9.png", 0.2f });
		assets.niveau.push_back(BackGround::Calque{ "1.8.png", 0.225f });
		assets.niveau.push_back(BackGround::Calque{ "1.7.png", 0.25f });
		assets.niveau.push_back(BackGround::Calque{ "1.6.png", 0.275f });
		assets.niveau.push_back(BackGround::Calque{ "1.5.png", 0.3f });
		assets.niveau.push_back(BackGround::Calque{ "1.4.png", 0.325f });
		assets.niveau.push_back(BackGround::Calque{ "1.3.png", 0.35f });
		assets.niveau.push_back(BackGround::Calque{ "1.2.png", 0.375f });
		assets.niveau.push_back(BackGround::Calque{ "1.1.png", 0.4f });
		break;
	}
	case 2: {
		assets.niveau.push_back(BackGround::Calque{ "2.4.png", 0.25f });
		assets.niveau.push_back(BackGround::Calque{ "2.3.png", 0.3f });
		assets.niveau.push_back(BackGround::Calque{ "2.2.png", 0.35f });
		assets.niveau.push_back(BackGround::Calque{ "2.1.png", 0.4f });
		break;
	}
	case 5: {
		assets.niveau.push_back(BackGround::Calque{ "Victory.png", 0.0f });
		break;
	}
	case 10: {
		assets.niveau.push_back(BackGround::Calque{ "GameOver.png", 0.0f });
		break;
	}
	}

	const char* chemin = SDL_GetBasePath();
	if (chemin) {
		for (auto& calque : assets.niveau) {
			std::string cheminComplet = std::string(chemin) + "/assets/" + calque.fichier;
			calque.texture = IMG_LoadTexture(rendu, cheminComplet.c_str());
			if (!calque.texture) {
				std::cerr << "Erreur lors du chargement de l'image : " << SDL_GetError() << std::endl;
			}
		}
	}
	else SDL_Log("Chemin de base : %s", SDL_GetError());
	if (niveaux != 10 && niveaux != 0) {
		return true;
	}
	else return false;
}

bool Assets::ChargerAssets(SDL_Renderer* rendu, Assets& assets)
{

	std::vector<SDL_Texture*> Idle;
	std::vector<SDL_Texture*> Attack;
	std::vector<SDL_Texture*> Hurt;
	std::vector<SDL_Texture*> Dead;
	std::vector<SDL_Texture*> Projectile;
	std::vector<SDL_Texture*> Phase1;
	std::vector<SDL_Texture*> Phase2;
	std::vector<SDL_Texture*> Phase3;
	std::vector<SDL_Texture*> Selectionner;
	std::vector<SDL_Texture*> PasSelectionner;
	std::array<std::vector<SDL_Texture*>, 4> PlayerAsset{ Idle, Attack, Hurt, Dead };
	std::array<std::vector<SDL_Texture*>, 4> Enemi_basicAsset{ Idle, Attack, Hurt, Dead };
	std::array<std::vector<SDL_Texture*>, 4> Enemi_doubleShotAsset{ Idle, Attack, Hurt, Dead };
	std::array<std::vector<SDL_Texture*>, 4> Enemi_fastShotAsset{ Idle, Attack, Hurt, Dead };
	std::array<std::vector<SDL_Texture*>, 4> Enemi_TankAsset{ Idle, Attack, Hurt, Dead };
	std::array<std::vector<SDL_Texture*>, 4> PlayerProjectile{ Projectile };
	std::array<std::vector<SDL_Texture*>, 4> EnnemiProjectile{ Projectile };
	std::array<std::vector<SDL_Texture*>, 4> Boss { Phase1, Phase2, Phase3 };
	std::array<std::vector<SDL_Texture*>, 4> Button{ Selectionner, PasSelectionner };

	const char* chemin = SDL_GetBasePath();

	std::array<std::string, 5> type = { "Player", "Enemi_basic", "Enemi_doubleShot", "Enemi_fastShot", "Enemi_Tank"}; //, "Boss" 
	std::array<std::string, 4> mode = { "Idle", "Attack", "Hurt", "Dead" };

	if (chemin) {
		for (int i = 0; i < type.size(); i++)
		{
			for (int y = 0; y < mode.size(); y++)
			{
				std::string a = "0";
				std::string cheminSpecial = "assets/" + type[i] + "/" + mode[y] + "/";

				for (auto const& dir_entry : std::filesystem::directory_iterator{ chemin + cheminSpecial })
				{
					std::string cheminStr = dir_entry.path().string();
					SDL_Texture* image = IMG_LoadTexture(rendu, cheminStr.c_str());
					int b = std::stoi(a);
					b++;
					a = std::to_string(b);

					if (image != nullptr)
					{
						switch (i)
						{
						case 0: PlayerAsset[y].push_back(image);
							break;
						case 1: Enemi_basicAsset[y].push_back(image);
							break;
						case 2: Enemi_doubleShotAsset[y].push_back(image);
							break;
						case 3: Enemi_fastShotAsset[y].push_back(image);
							break;
						case 4: Enemi_TankAsset[y].push_back(image);
							break;
						}

					}
				}
			}
		}
		for (int i = 0; i < 2; i++)
		{
			std::string dossier = std::string(chemin)
				+ "assets/Boss/Phase"
				+ std::to_string(i + 1) + "/";

			Boss[i].push_back(
				IMG_LoadTexture(rendu, (dossier + "Idle.png").c_str()));

			Boss[i].push_back(
				IMG_LoadTexture(rendu, (dossier + "Attack.png").c_str()));

			if (i == 1)
			{
				Boss[i].push_back(
					IMG_LoadTexture(rendu, (dossier + "Slow.png").c_str()));
			}
		}
		std::string cheminSpecial = "assets/Button/Selectionner";

		for (auto const& dir_entry : std::filesystem::directory_iterator{ chemin + cheminSpecial })
		{
			std::string cheminStr = dir_entry.path().string();
			SDL_Texture* image = IMG_LoadTexture(rendu, cheminStr.c_str());
			if (image != nullptr) Button[0].push_back(image);
		}
		cheminSpecial = "assets/Button/PasSelectionner";

		for (auto const& dir_entry : std::filesystem::directory_iterator{ chemin + cheminSpecial })
		{
			std::string cheminStr = dir_entry.path().string();
			SDL_Texture* image = IMG_LoadTexture(rendu, cheminStr.c_str());
			if (image != nullptr) Button[1].push_back(image);
		}

		std::string CheminSpecial = "assets/Projectile_Player.png";
		std::string cheminStr = chemin + CheminSpecial;
		SDL_Texture* image = IMG_LoadTexture(rendu, cheminStr.c_str());
		PlayerProjectile[0].push_back(image);

		CheminSpecial = "assets/Projectile_Enemi.png";
		cheminStr = chemin + CheminSpecial;
		image = IMG_LoadTexture(rendu, cheminStr.c_str());
		EnnemiProjectile[0].push_back(image);

		std::vector<SDL_Texture*> BarPhase1;
		std::vector<SDL_Texture*> BarPhase2;
		std::array<std::vector<SDL_Texture*>, 4> BossLifeBar{ BarPhase1, BarPhase2 };

		// Chargement des images 1.png, 2.png, 3.png (Phase 1)
		for (int i = 1; i <= 3; i++) {
			std::string cheminBar = std::string(chemin) + "assets/healthbar/" + std::to_string(i) + ".png";
			SDL_Texture* img = IMG_LoadTexture(rendu, cheminBar.c_str());
			if (img != nullptr) BossLifeBar[0].push_back(img);
		}

		// Chargement des images 4.png, 5.png, 6.png (Phase 2)
		for (int i = 4; i <= 6; i++) {
			std::string cheminBar = std::string(chemin) + "assets/healthbar/" + std::to_string(i) + ".png";
			SDL_Texture* img = IMG_LoadTexture(rendu, cheminBar.c_str());
			if (img != nullptr) BossLifeBar[1].push_back(img);
		}

		assets.texture.push_back(PlayerAsset);
		assets.texture.push_back(Enemi_basicAsset);
		assets.texture.push_back(Enemi_doubleShotAsset);
		assets.texture.push_back(Enemi_fastShotAsset);
		assets.texture.push_back(Enemi_TankAsset);
		assets.texture.push_back(Boss);
		assets.texture.push_back(PlayerProjectile);
		assets.texture.push_back(EnnemiProjectile);
		assets.texture.push_back(Button);
		assets.texture.push_back(BossLifeBar);
	}
	return true;
}

