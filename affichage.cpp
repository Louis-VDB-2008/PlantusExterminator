
#include <SDL3/SDL_filesystem.h>
#include <SDL3_image/SDL_image.h>
#include <string>

#include "affichage.hpp"

namespace {
    bool remplir(Game& game, SDL_Renderer* rendu, Assets& assets,
        Entity::entityData& data, float target, float cd_Attack)
    {
        if (target >= 1 && target <= 4 && data.etat < 2)
        {
            int nouvelEtat = (cd_Attack - game.Time >= 1) ? 1 : 0;
            if (data.etat != nouvelEtat)
            {
                data.etat = nouvelEtat;
                data.timer = 0;
            }
        }

        std::array<std::vector<SDL_Texture*>, 4> animations = assets.texture[target];


        if (animations[data.etat].empty())
        {
            data.animationFinished = true;
            return true;
        }

        int image = data.timer *10; // rapiditer de l'animation
        int nbImages = animations[data.etat].size();

        // Fin de l'animation
        if (image >= nbImages)
        {
            if (data.etat == 3)
            {
                // Rester sur la derniere image de mort
                image = nbImages - 1;
                data.animationFinished = true;
            }
            else
            {
                // Retour a Idle
                data.etat = 0;
                data.timer = 0;
                image = 0;
                data.animationFinished = true;
            }
        }

        const SDL_FRect destination
        {
            data.position_x,
            data.position_y,
            target >= 1 && target <= 4 ? data.width + 50 : (target == 5 ? data.width + 100 : data.width),
            target >= 1 && target <= 4 ? data.height + 50 :(target == 5 ? data.height + 100 : data.height)
        };
        return SDL_RenderTexture(rendu, animations[data.etat][image],nullptr, &destination);
    }


    bool afficherBoss(SDL_Renderer* rendu, Assets& assets, Boss& boss)
    {
        Entity::entityData data = boss.data_E;
        int phase = boss.Phase - 1;
        int image = 0;

        constexpr float slowDuration = 1.5f;
        constexpr float slowInterval = 0.15f;
        constexpr float attackDuration = 0.5f;

        switch (data.etat)
        {
        case Boss::IDLE:
        {
            image = 0;
            break;
        }

        case Boss::ATTACK:
        {
            image = 1;
            if (data.timer >= attackDuration)
            {
                data.etat = Boss::IDLE;
                data.timer = 0;
                image = 0;
            }
            break;
        }

        case Boss::SLOW:
        {
            int alternance = static_cast<int>(data.timer / slowInterval);
            image = (alternance % 2 == 0) ? 2 : 0;
            if (data.timer >= slowDuration || boss.Phase != 2)
            {
                data.etat = Boss::IDLE;
                data.timer = 0;
                image = 0;
            }
            break;
        }
        }

        std::vector<SDL_Texture*> textures = assets.texture[5][phase];

        const SDL_FRect destination
        {
            data.position_x,
            data.position_y,
            data.width + 100,
            data.height + 100
        };
        return SDL_RenderTexture(rendu, textures[image], nullptr, &destination);
    }

	bool Buttons(Game& game, SDL_Renderer* rendu, Assets& assets, int choix) {
		for (int i = 0; i < assets.texture[8][0].size(); i++) {
			const SDL_FRect destination
			{
			   250 + 70 *i,
			   400,
			   60,
			   60,
			};
			if (!SDL_RenderTexture(rendu, assets.texture[8][choix == i ? 0: 1][i], nullptr, &destination)) return false;
		}
	}

    void afficherBarreDeVieBoss(SDL_Renderer* rendu, Assets& assets, Boss& boss)
    {
        // Vérification
        const float vieMax = 200.0f;
        float vieActuelle = boss.data_E.life;

        float ratio = vieActuelle / vieMax;
        ratio = std::clamp(ratio, 0.0f, 1.0f);

        float phaseIndex = boss.Phase - 1; // 0 pour Phase 1 (gris), 1 pour Phase 2 (rouge)
        phaseIndex = std::clamp(phaseIndex, 0.0f, 1.0f);

        if (assets.texture[9][phaseIndex].size() < 3) return;

        SDL_Texture* texFond = assets.texture[9][phaseIndex][0]; // 1.png ou 4.png en fonction de la phase
        SDL_Texture* texFill = assets.texture[9][phaseIndex][1]; // 2.png ou 5.png
        SDL_Texture* texCadre = assets.texture[9][phaseIndex][2]; // 3.png ou 6.png

        const SDL_FRect pos{
            200.0f,
            20.0f,
            400.0f,
            50.0f
        };
        SDL_RenderTexture(rendu, texFond, nullptr, &pos); //Fond vide

        float texW = 0.0f;
        float texH = 0.0f;
        SDL_GetTextureSize(texFill, &texW, &texH);//rouge rognée en foncion de la vie

        const SDL_FRect redFill{ 0.0f, 0.0f, texW * ratio, texH };
        const SDL_FRect cadreFill{ pos.x, pos.y, pos.w * ratio, pos.h };
        SDL_RenderTexture(rendu, texFill, &redFill, &cadreFill);

        SDL_RenderTexture(rendu, texCadre, nullptr, &pos); // Cadre et cœur par-dessus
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

	std::string Life = "Vie restante : " + std::to_string(static_cast<int>(game.playerData.life));
	Stat.push_back(Life.c_str());

	const Uint64 maintenant = SDL_GetTicksNS();
	const int dt = static_cast<int>(game.Time);
	std::string Time = "Time : " + std::to_string(dt);
	Stat.push_back(Time.c_str());

    std::string Level = "Level : " + std::to_string(game.niveau);
    Stat.push_back(Life.c_str());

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
    for (int i = 0; i < game.EnnemiData.size(); i++)
    {
        if (game.jouable)
        {
            std::unique_ptr<Enemy> &ennemi = game.EnnemiData[i];

            if (ennemi->data_E.type == 6)
            {
                Boss* boss = dynamic_cast<Boss*>(ennemi.get());

                if (boss == nullptr || !afficherBoss(rendu, assets, *boss)) return false;
                afficherBarreDeVieBoss(rendu, assets, *boss);
            }
            else
            {
                if (!remplir(game, rendu, assets,ennemi->data_E,ennemi->data_E.type - 1,ennemi->cd_attak)) return false;
            }
        }

    }

	if (game.jouable && !remplir(game, rendu, assets, game.playerData, 0, 0)) return false;
	if (!game.jouable && !(Buttons(game, rendu, assets, choix))) return false;
	afficherParametre(rendu, game);
	return SDL_RenderPresent(rendu);
}