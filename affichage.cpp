
#include <SDL3/SDL_filesystem.h>
#include <SDL3_image/SDL_image.h>
#include <string>


#include "affichage.hpp"


namespace {
    bool remplir(Game& game, SDL_Renderer* rendu, Assets& assets, Entity::entityData& data, float target, float cd_Attack)
    {
		int image = data.timer * 15;
		if (image >= assets.texture[target][data.etat].size()) {
			data.timer = 0;
			image = 0;
			data.etat = 0;
		}
		if (target >= 1 && target <= 4 && (cd_Attack - game.Time) >= 1) {
			data.etat = 1;
		}
		else if (target >= 1 && target <= 4 && (cd_Attack - game.Time) < 1){
			data.etat = 0;
		}
		if (image >= assets.texture[target][data.etat].size()) {
			data.timer = 0;
			image = 0;
			data.etat = 0;
		}
		const SDL_FRect destination
		{
		   static_cast<float>(data.position_x),
		   static_cast<float>(data.position_y),
		   target >= 1 && target <= 4 ? data.width +50 : (target == 5 ? data.width +100: data.width),
		   target >= 1 && target <= 4 ? data.height + 50 : (target == 5 ? data.height + 100 : data.height),
		};

		if (!SDL_RenderTexture(rendu, assets.texture[target][data.etat][image], nullptr, &destination)) {
			return false;
		}
		return true;
    }

	bool Buttons(Game& game, SDL_Renderer* rendu, Assets& assets, int choix) {
		for (int i = 0; i < assets.texture[8][0].size(); i++) {
			const SDL_FRect destination
			{
			   300 + 70 *i,
			   300,
			   60,
			   60,
			};

			if (!SDL_RenderTexture(rendu, assets.texture[8][choix == i ? 0: 1][i], nullptr, &destination)) {
				return false;
			}
		}
	}
}


void parallaxe(SDL_Renderer* rendu, BackGround* level, std::vector<BackGround::Calque>* calques)
{
	Uint64 t64_2 = SDL_GetTicksNS();
	int t2 = static_cast<int>(t64_2 / 1.0e7f);

	for (auto& calque : *calques) {
		calque.positionX = -std::fmod(t2 * calque.facteur, 800);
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

bool dessiner(SDL_Renderer* rendu, Game& game, std::vector<BackGround::Calque>* calques, Assets& assets, int choix)
{

	SDL_RenderClear(rendu);
	parallaxe(rendu, &game.level, calques);
	for (int i = 0; i < game.bulletsData.size(); i++) {
		if (game.jouable && !remplir(game, rendu, assets, game.bulletsData[i].data_B, game.bulletsData[i].data_B.type+6, 0)) {
			return false;
		}
	}
	for (int i = 0; i < game.EnnemiData.size(); i++) {
		if (game.jouable && !remplir(game, rendu, assets, game.EnnemiData[i]->data_E, game.EnnemiData[i]->data_E.type-1, game.EnnemiData[i]->cd_attak)) {
			return false;
		}
	}


	if (game.jouable && !remplir(game, rendu, assets, game.playerData, 0, 0)) {
		return false;
	}

	if (!game.jouable && !(Buttons(game, rendu, assets, choix))) {
		return false;
	}
	afficherParametre(rendu, game);
	return SDL_RenderPresent(rendu);
}