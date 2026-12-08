
#include <SDL3/SDL_filesystem.h>
#include <SDL3_image/SDL_image.h>

#include "affichage.hpp"

namespace {
    bool remplir(SDL_Renderer* rendu, const Entity::entityData& r,
        Uint8 rouge, Uint8 vert, Uint8 bleu)
    {
        const SDL_FRect zone{ r.position_x, r.position_y, r.width, r.height };
        return SDL_SetRenderDrawColor(rendu, rouge, vert, bleu, 255)
            && SDL_RenderFillRect(rendu, &zone);
    }
}


int parallaxe(SDL_Renderer* rendu, int* posx, BackGround* level1, std::array<BackGround::Calque, 10>* calques)
{

	const char* chemin = SDL_GetBasePath();
	if (chemin == nullptr) {
		std::cerr << "Erreur lors de la récupération du chemin de base : " << SDL_GetError() << std::endl;
		return 1;
	}

	for (auto& calque : *calques) {
		std::string cheminComplet = std::string(chemin) + "/assets/" + calque.fichier;
		calque.texture = IMG_LoadTexture(rendu, cheminComplet.c_str());
		if (!calque.texture) {
			std::cerr << "Erreur lors du chargement de l'image : " << SDL_GetError() << std::endl;
			return 1;
		}
		calque.positionX = 0;
	}

	for (auto& calque : *calques) {
		calque.positionX -= *posx * calque.facteur;
		if (calque.positionX <= -800.0f) {
			calque.positionX += 800.0f;
		}
		level1->chargerCalques(rendu, calque);
	}
	for (int i = 0; i < calques->size(); ++i) {
		SDL_DestroyTexture((*calques)[i].texture);

	}

	return 0;
}

bool dessiner(SDL_Renderer* rendu, Game& game, Entity::entityData data, std::array<BackGround::Calque, 10>* calques)
{
	const bool gagne = false;

	if (!gagne && !remplir(rendu, data, 65, 220, 205)) {
		return false;
	}
	//int result = parallaxe(rendu, &data.position_x, &game.level1, calques);
	return remplir(rendu, data, 255, 180, 65) && SDL_RenderPresent(rendu);

}