#pragma once

#include <SFML/Audio.hpp>
#include <map>
#include <memory>
#include <optional>
#include <string>

namespace atoms {

class SoundSystem {
    struct SoundEntry {
        sf::SoundBuffer buf;
        std::optional<sf::Sound> snd;
    };

    std::map<std::string, SoundEntry> sounds;
    float masterVolume = 70.f;

    static sf::SoundBuffer makeTone(float freqHz, float durationSec,
                                    float attack=0.01f, float decay=0.15f,
                                    float freqEnd=-1.f, float volume=1.f);
    static sf::SoundBuffer makeNoise(float durationSec, float attack=0.005f,
                                     float decay=0.12f, float volume=0.6f);
    static sf::SoundBuffer makeChord(float f1, float f2, float dur,
                                     float attack=0.02f, float decay=0.25f);
    void reg(const std::string& name, sf::SoundBuffer buf);

public:
    SoundSystem();
    void play(const std::string& name);
    void playReaktion(int typ);
    void setVolume(float v);
    float getVolume() const;
};

SoundSystem& sfx();

} // namespace atoms
