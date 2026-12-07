#include "Game.hpp"


int Game::parallaxe(SDL_Renderer* rendu, float posx)
{
	std::array<BackGround::Calque, 3> calques = {
		BackGround::Calque{ "2.2.png", 0.2 },
		BackGround::Calque{ "2.6.png", 0.5 },
		BackGround::Calque{ "2.9.png", 1.0 }
	};

	const char* chemin = SDL_GetBasePath();
	if (chemin == nullptr) {
		std::cerr << "Erreur lors de la récupération du chemin de base : " << SDL_GetError() << std::endl;
		return 1;
	}

	for (auto& calque : calques) {
		std::string cheminComplet = std::string(chemin) + "/assets/" + calque.fichier;
		calque.texture = IMG_LoadTexture(rendu, cheminComplet.c_str());
		if (!calque.texture) {
			std::cerr << "Erreur lors du chargement de l'image : " << SDL_GetError() << std::endl;
			return 1;
		}
		calque.positionX = 0;
	}

	for (auto& calque : calques) {
		calque.positionX -= posx * calque.facteur;
		if (calque.positionX <= -800.0f) {
			calque.positionX += 800.0f;
		}
		level1.chargerCalques(rendu, calque);
	}
	return 0;
}
