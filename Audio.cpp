#include "Audio.h"
#include <filesystem>

Audio::~Audio()
{
    Stop();
}


bool Audio::Load(const std::filesystem::path& path)
{
    if (!SDL_LoadWAV(path.string().c_str(), &spec, &buffer, &length))
    {
        SDL_Log("%s", SDL_GetError());
        return false;
    }
    return true;
}

void Audio::Play() // fonction pour jouer une musique sur SDL
{
    SDL_AudioStream* stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);

    if (!SDL_PutAudioStreamData(stream, buffer, length) || !SDL_FlushAudioStream(stream) || !SDL_ResumeAudioStreamDevice(stream))
    {
        SDL_DestroyAudioStream(stream);
        return;
    }
    streams.push_back(stream);
}

void Audio::Stop() //Detruit les musique quand elle sont stoper;
{
    for (SDL_AudioStream* stream : streams)
    {
        SDL_DestroyAudioStream(stream);
    }
    streams.clear();
}

void Audio::Update()
{
    for (std::vector<SDL_AudioStream*>::iterator i = streams.begin(); i != streams.end();) // iterateur de i, pour faire une boucle du debut a la fin
    {
        if (SDL_GetAudioStreamQueued(*i) == 0 && SDL_GetAudioStreamAvailable(*i) == 0) // fonction SDL pour audio qui prend un pointeur SDL_AudioStream
        {
            SDL_DestroyAudioStream(*i);
            i = streams.erase(i);
        }
        else
        {
            ++i; // seulement si on erase parceque sinon on saute un elments vue que erase decale
        }
    }
}

bool Audio::IsPlaying() const // verifie que la musique est jouer avec les fonction SDL pour l'audio
{
    for (SDL_AudioStream* stream : streams)
    {
        if (!SDL_AudioStreamDevicePaused(stream)&& (SDL_GetAudioStreamQueued(stream) > 0 || SDL_GetAudioStreamAvailable(stream) > 0))
        {
            return true;
        }
    }

    return false;
}

