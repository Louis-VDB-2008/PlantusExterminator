#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <filesystem>

class Audio
{
public:

    Audio() = default;
    ~Audio();
    std::vector<SDL_AudioStream*> streams; //vector de sons jouer actuellement
    SDL_AudioSpec spec{}; // Contient les informations du son.

    Uint8* buffer = nullptr; // Pointeur vers le buffer des données audio.
    Uint32 length = 0; // Taille du buffer

    void Play();
    void Stop();
    void Update();
    bool Load(const std::filesystem::path& path);
    bool IsPlaying() const;


};