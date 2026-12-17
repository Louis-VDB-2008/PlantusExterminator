#include "Audio.h"
#include <filesystem>

Audio::~Audio()
{
    Stop();
    SDL_free(buffer);
}


bool Audio::Load(const std::filesystem::path& path)
{
    if (buffer != nullptr)
    {
        return false;
    }

    if (!SDL_LoadWAV(path.string().c_str(), &spec, &buffer, &length))
    {
        SDL_Log("%s", SDL_GetError());
        return false;
    }

    return true;
}

void Audio::Play()
{
    if (buffer == nullptr)
    {
        return;
    }

    SDL_AudioStream* stream = SDL_OpenAudioDeviceStream(
        SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
        &spec, nullptr, nullptr);

    if (stream == nullptr)
    {
        return;
    }

    if (!SDL_PutAudioStreamData(stream, buffer, length)
        || !SDL_FlushAudioStream(stream)
        || !SDL_ResumeAudioStreamDevice(stream))
    {
        SDL_DestroyAudioStream(stream);
        return;
    }

    streams.push_back(stream);
}

void Audio::Stop()
{
    for (SDL_AudioStream* stream : streams)
    {
        SDL_DestroyAudioStream(stream);
    }

    streams.clear();
}

void Audio::Update()
{
    for (auto it = streams.begin(); it != streams.end();)
    {
        if (SDL_GetAudioStreamQueued(*it) == 0
            && SDL_GetAudioStreamAvailable(*it) == 0)
        {
            SDL_DestroyAudioStream(*it);
            it = streams.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

bool Audio::IsPlaying() const
{
    for (SDL_AudioStream* stream : streams)
    {
        if (!SDL_AudioStreamDevicePaused(stream)
            && (SDL_GetAudioStreamQueued(stream) > 0
                || SDL_GetAudioStreamAvailable(stream) > 0))
        {
            return true;
        }
    }

    return false;
}

