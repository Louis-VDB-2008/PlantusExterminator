#pragma once
#include <iostream>
#include <array>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3_image/SDL_image.h>

#include "BackGround.hpp"


class Game {
public:
	int parallaxe(SDL_Renderer* rendu, float posx);
	BackGround level1;

};