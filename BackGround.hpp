#pragma once
#include <SDL3/SDL_render.h>


class BackGround {
public:
	struct Calque {
		const char* fichier;
		double facteur;
		SDL_Texture* texture = nullptr;
		float positionX = 0.0f;
	};
	
	bool chargerCalques(SDL_Renderer* rendu, Calque& calque) {
		calque.positionX = 0;
		SDL_FRect rect = { calque.positionX, 0.0f, 800.0f, 600.0f };
		if (!SDL_RenderTexture(rendu, calque.texture, nullptr, &rect))
			return false;
		return SDL_RenderTexture(rendu, calque.texture, nullptr, &rect);
	}
};