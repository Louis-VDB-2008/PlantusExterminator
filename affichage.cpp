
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


void parallaxe(SDL_Renderer* rendu, BackGround* level1, std::array<BackGround::Calque, 10>* calques, Uint64 t64)
{
	Uint64 t64_2 = SDL_GetTicksNS();
	int t2 = static_cast<int>(t64_2 / 1.0e7f);

	int t = static_cast<int>(t64 / 1.0e9f);
	for (auto& calque : *calques) {

		calque.positionX = -t2 * calque.facteur;
		int decalage = calque.positionX;
		int facteur = decalage / -800;
		if (calque.positionX <= -800.0f) {
			calque.positionX += 800.0f * facteur;
		}
		level1->chargerCalques(rendu, calque);
	}
}

bool dessiner(SDL_Renderer* rendu, Game& game, Entity::entityData data, std::array<BackGround::Calque, 10>* calques, Uint64 t)
{
	const bool gagne = false;

	if (!gagne && !remplir(rendu, data, 65, 220, 205)) {
		return false;
	}
	parallaxe(rendu, &game.level1, calques, t);
	return remplir(rendu, data, 255, 180, 65) && SDL_RenderPresent(rendu);

}