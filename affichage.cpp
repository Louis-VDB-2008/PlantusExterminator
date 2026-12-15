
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


/*		const SDL_FRect destination
		{
		   static_cast<float>(data.position_x),
		   static_cast<float>(data.position_y),
		   data.width,
		   data.height,
		};
		if (!SDL_RenderTexture(rendu, assets.texture[a][0][0], nullptr, &destination)) {
			return false;
		}*/

    }


}


void parallaxe(SDL_Renderer* rendu, BackGround* level, std::vector<BackGround::Calque>* calques)
{
	Uint64 t64_2 = SDL_GetTicksNS();
	int t2 = static_cast<int>(t64_2 / 1.0e7f);

	for (auto& calque : *calques) {

		calque.positionX = -t2 * calque.facteur;
		float decalage = calque.positionX;
		float facteur = decalage / -800;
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
	const int dt = static_cast<int>(game.Time);
	std::string Time = "Time : " + std::to_string(dt);
	Stat.push_back(Time.c_str());

	SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
	for (int i = 0; i < Stat.size(); i++) {
		SDL_RenderDebugText(rendu, 20.0f, 20.0f+i*10, Stat[i]);
	}
}

bool dessiner(SDL_Renderer* rendu, Game& game, std::vector<BackGround::Calque>* calques, Assets& assets)
{

	SDL_RenderClear(rendu);
	parallaxe(rendu, &game.level, calques);
	for (int i = 0; i < game.bulletsData.size(); i++) {
		Uint8 couleur = game.bulletsData[i].data_B.type * 150;
		if (game.jouable && !remplir(rendu, game.bulletsData[i].data_B, couleur+100, couleur+190, couleur+150)) {
			return false;

		}
	}
	for (int i = 0; i < game.EnnemiData.size(); i++) {
		Uint8 couleur = game.EnnemiData[i]->data_E.type * 100;
		if (game.jouable && !remplir(rendu, game.EnnemiData[i]->data_E, couleur +200, couleur, couleur+25)) {
			return false;
		}
	}

	afficherParametre(rendu, game);

	const SDL_FRect destination{
		   static_cast<float>(game.playerData.position_x),
		   static_cast<float>(game.playerData.position_y),
		   game.playerData.width,
		   game.playerData.height,
	};
	if (!SDL_RenderTexture(rendu, assets.texture[0][0][0], nullptr, &destination)) {
		return false;
	}
	
	return SDL_RenderPresent(rendu);
}