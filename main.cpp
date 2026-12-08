#include <SDL3/SDL.h>

#include <cmath>
#include <string>
#include <algorithm>

#include "affichage.hpp"

int main()
{

	constexpr double windowWidth = 800.0;
	constexpr double windowHeight = 600.0;

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_Log("Initialisation : %s", SDL_GetError());
		return 1;
	}

	SDL_Window* fenetre = nullptr;
	SDL_Renderer* rendu = nullptr;

	if (!SDL_CreateWindowAndRenderer("Decouverte SDL", windowWidth, windowHeight, 0, &fenetre, &rendu)) {
		SDL_Log("Creation de la fenetre : %s", SDL_GetError());
		SDL_Quit();
		return 1;
	}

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

	Uint64 precedent = SDL_GetTicksNS();
	Game game;
	bool continuer = true;
	while (continuer) {
		SDL_Event evenement;
		while (SDL_PollEvent(&evenement)) {
			if (evenement.type == SDL_EVENT_QUIT) {
				continuer = false;
			}
		}
		if (!continuer) break;
		const Uint64 maintenant = SDL_GetTicksNS();
		const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
		precedent = maintenant;
		const bool* touches = SDL_GetKeyboardState(nullptr);
		float dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
		const float dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];

		run(game, dx, dy, dt, *rendu);
		if (!dessiner(rendu, game, game.playerData, &calques)) {
			SDL_Log("Dessin : %s", SDL_GetError());
			break;
		}
		SDL_Delay(16);


	}
	SDL_DestroyRenderer(rendu);
	SDL_DestroyWindow(fenetre);
	SDL_Quit();
	return 0;
}