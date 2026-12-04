#include "Sfx.h"
#include <SFML/Audio.hpp>
#include <filesystem>
#include <list>
#include <map>

namespace
{
    std::map<std::string, sf::SoundBuffer> buffers;
    std::list<sf::Sound> sounds;
}

void Sfx::play(const std::string& name)
{
    auto it = buffers.find(name);
    if (it == buffers.end())
    {
        std::string path = "../assets/sfx/" + name + ".ogg";
        if (!std::filesystem::exists(path)) path = "../assets/sfx/" + name + ".wav";

        sf::SoundBuffer buffer;
        if (!buffer.loadFromFile(path)) return;
        it = buffers.emplace(name, std::move(buffer)).first;
    }

    sounds.remove_if([](const sf::Sound& s) { return s.getStatus() == sf::Sound::Status::Stopped; });
    sounds.emplace_back(it->second).play();
}
