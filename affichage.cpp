
#include <SDL3/SDL_filesystem.h>
#include <SDL3_image/SDL_image.h>

#include "affichage.hpp"

namespace {
    bool remplir(SDL_Renderer* rendu, const Player& r,
        Uint8 rouge, Uint8 vert, Uint8 bleu)
    {
        const SDL_FRect zone{ r.x, r.y, r.w, r.h };
        return SDL_SetRenderDrawColor(rendu, rouge, vert, bleu, 255)
            && SDL_RenderFillRect(rendu, &zone);
    }
}


int parallaxe(SDL_Renderer* rendu, float* posx, BackGround* level1)
{
	std::array<BackGround::Calque, 10> calques = {
		BackGround::Calque{ "2.10.png", 0.2 },
		BackGround::Calque{ "2.9.png", 0.2 },
		BackGround::Calque{ "2.8.png", 0.3 },
		BackGround::Calque{ "2.7.png", 0.3 },
		BackGround::Calque{ "2.6.png", 0.4 },
		BackGround::Calque{ "2.5.png", 0.5 },
		BackGround::Calque{ "2.4.png", 0.6 },
		BackGround::Calque{ "2.3.png", 0.7 },
		BackGround::Calque{ "2.2.png", 1.0 },
		BackGround::Calque{ "2.1.png", 1.0 }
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
		calque.positionX -= *posx * calque.facteur;
		if (calque.positionX <= -800.0f) {
			calque.positionX += 800.0f;
		}
		level1->chargerCalques(rendu, calque);
	}
	for (int i = 0; i < calques.size(); ++i) {
		SDL_DestroyTexture(calques[i].texture);

	}

	return 0;
}

bool dessiner(SDL_Renderer* rendu, Game& game)
{
	const bool gagne = false;
/*	if (!SDL_SetRenderDrawColor(rendu, 20, gagne ? 95 : 30,
		gagne ? 58 : 48, 255) ||
		!SDL_RenderClear(rendu)) {
		return false;
	}*/
	if (!gagne && !remplir(rendu, game.player, 65, 220, 205)) {
		return false;
	}
	int result = parallaxe(rendu, &game.player.x, &game.level1);
	return remplir(rendu, game.player, 255, 180, 65) && SDL_RenderPresent(rendu);

}