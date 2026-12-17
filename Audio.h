#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <filesystem>

class Audio
{
private:
    std::vector<SDL_AudioStream*> streams;
    SDL_AudioSpec spec{};

    Uint8* buffer = nullptr;
    Uint32 length = 0;

public:
    Audio() = default;
    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;

    bool Load(const std::filesystem::path& path);

    void Play();
    void Stop();
    void Update();

    bool IsPlaying() const;

    ~Audio();
};