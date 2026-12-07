#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <cmath>
#include <string>

#include "Game.hpp"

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

	SDL_FRect rectangle = { 100.0f, 500.0f, 32.0f, 32.0f };


	Game game;
	bool continuer = true;
	while (continuer) {
		SDL_Event evenement;
		while (SDL_PollEvent(&evenement)) {
			if (evenement.type == SDL_EVENT_QUIT) {
				continuer = false;
			}
		}

		SDL_SetRenderDrawColor(rendu, 0.0f, 0.0f, 0.0f, 255.0f);
		SDL_RenderClear(rendu);
		SDL_SetRenderDrawColor(rendu, 255.0f, 0.0f, 0.0f, 255.0f);
		SDL_RenderFillRect(rendu, &rectangle);

		game.parallaxe(rendu, rectangle.x);
		SDL_RenderPresent(rendu);
	}
	SDL_DestroyRenderer(rendu);
	SDL_DestroyWindow(fenetre);
	SDL_Quit();
	return 0;
}