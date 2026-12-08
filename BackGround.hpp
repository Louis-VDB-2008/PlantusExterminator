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
		SDL_FRect rect = { calque.positionX, 0.0f, 800.0f, 600.0f };
		SDL_FRect rect2 = { calque.positionX+800, 0.0f, 800.0f, 600.0f };
		if (!SDL_RenderTexture(rendu, calque.texture, nullptr, &rect))
			return false;
		if (!SDL_RenderTexture(rendu, calque.texture, nullptr, &rect2))
			return false;
		return SDL_RenderTexture(rendu, calque.texture, nullptr, &rect);
	}

};