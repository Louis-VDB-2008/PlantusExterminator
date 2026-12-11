
#include <SDL3/SDL_filesystem.h>
#include <SDL3_image/SDL_image.h>
#include <string>


#include "affichage.hpp"


namespace {
    bool remplir(SDL_Renderer* rendu, const Entity::entityData& r, Uint8 rouge, Uint8 vert, Uint8 bleu)
    {
        const SDL_FRect zone{ r.position_x, r.position_y, r.width, r.height };
        return SDL_SetRenderDrawColor(rendu, rouge, vert, bleu, 255)
            && SDL_RenderFillRect(rendu, &zone);
    }
}


void parallaxe(SDL_Renderer* rendu, BackGround* level, std::vector<BackGround::Calque>* calques, Uint64 t64)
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
		level->chargerCalques(rendu, calque);
	}
}

void afficherParametre(SDL_Renderer* rendu, Game& game) {
	std::vector<const char*> Stat;
	std::string Score = "Score : " + std::to_string(game.score);

	Stat.push_back(Score.c_str());
	std::string Life = "Vie restante : " + std::to_string(game.playerData.life);
	Stat.push_back(Life.c_str());

	const Uint64 maintenant = SDL_GetTicksNS();
	const int dt = (maintenant / 1.0e9f);
	std::string Time = "Time : " + std::to_string(dt);
	Stat.push_back(Time.c_str());

	SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
	for (int i = 0; i < Stat.size(); i++) {
		SDL_RenderDebugText(rendu, 20, 20+i*10, Stat[i]);
	}
}

bool dessiner(SDL_Renderer* rendu, Game& game, Entity::entityData data, std::vector<BackGround::Calque>* calques, Uint64 t, std::vector<Bullet> bulletsData, std::vector<std::unique_ptr<Enemy>>& EnnemiData)
{
	SDL_RenderClear(rendu);
	const bool gagne = false;
	parallaxe(rendu, &game.level, calques, t);
	if (!gagne && !remplir(rendu, data, 0, 0, 255)) {
		return false;
	}
	for (int i = 0; i < game.bulletsData.size(); i++) {
		int couleur = game.bulletsData[i].data_B.type * 150;
		if (!gagne && !remplir(rendu, game.bulletsData[i].data_B, couleur+100, couleur+190, couleur+150)) {
			return false;
		}
	}
	for (int i = 0; i < game.EnnemiData.size(); i++) {
		int couleur = game.EnnemiData[i]->data_E.type * 100;
		if (!gagne && !remplir(rendu, game.EnnemiData[i]->data_E, couleur +200, couleur, couleur+25)) {
			return false;
		}
	}

	afficherParametre(rendu, game);

	SDL_SetRenderDrawColor(rendu, 52, 152, 219, 255);
	return remplir(rendu, data, 255, 180, 65) && SDL_RenderPresent(rendu);
}