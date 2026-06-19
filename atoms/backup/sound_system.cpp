#include "sound_system.hpp"

#include <cmath>
#include <random>
#include <algorithm>

namespace atoms {

sf::SoundBuffer SoundSystem::makeTone(float freqHz, float durationSec,
                                      float attack, float decay,
                                      float freqEnd, float volume)
{
    const unsigned SR = 44100;
    unsigned N = (unsigned)(durationSec * SR);
    std::vector<std::int16_t> samples(N);
    for (unsigned i = 0; i < N; ++i) {
        float t = (float)i / SR;
        float env = 1.f;
        if (t < attack) env = t / attack;
        else {
            float d = (t - attack) / std::max(decay, 0.001f);
            env = std::max(0.f, 1.f - d);
        }
        float freq = (freqEnd > 0.f)
            ? freqHz + (freqEnd - freqHz) * (t / durationSec)
            : freqHz;
        samples[i] = (std::int16_t)(32767.f * volume * env * std::sin(2.f * 3.14159265f * freq * t));
    }
    sf::SoundBuffer b;
    [[maybe_unused]] bool ok1 = b.loadFromSamples(samples.data(), N, 1, SR, {sf::SoundChannel::Mono});
    return b;
}

sf::SoundBuffer SoundSystem::makeNoise(float durationSec, float attack,
                                       float decay, float volume)
{
    const unsigned SR = 44100;
    unsigned N = (unsigned)(durationSec * SR);
    std::vector<std::int16_t> samples(N);
    std::mt19937 rng(42);
    std::uniform_real_distribution<float> dist(-1.f, 1.f);
    for (unsigned i = 0; i < N; ++i) {
        float t = (float)i / SR;
        float env = 1.f;
        if (t < attack) env = t / attack;
        else env = std::max(0.f, 1.f - (t - attack) / std::max(decay, 0.001f));
        samples[i] = (std::int16_t)(32767.f * volume * env * dist(rng));
    }
    sf::SoundBuffer b;
    [[maybe_unused]] bool ok2 = b.loadFromSamples(samples.data(), N, 1, SR, {sf::SoundChannel::Mono});
    return b;
}

sf::SoundBuffer SoundSystem::makeChord(float f1, float f2, float dur,
                                       float attack, float decay)
{
    const unsigned SR = 44100;
    unsigned N = (unsigned)(dur * SR);
    std::vector<std::int16_t> samples(N);
    for (unsigned i = 0; i < N; ++i) {
        float t = (float)i / SR;
        float env = 1.f;
        if (t < attack) env = t / attack;
        else env = std::max(0.f, 1.f - (t - attack) / std::max(decay, 0.001f));
        float s = 0.5f * std::sin(2.f * 3.14159265f * f1 * t)
                + 0.5f * std::sin(2.f * 3.14159265f * f2 * t);
        samples[i] = (std::int16_t)(32767.f * 0.7f * env * s);
    }
    sf::SoundBuffer b;
    [[maybe_unused]] bool ok3 = b.loadFromSamples(samples.data(), N, 1, SR, {sf::SoundChannel::Mono});
    return b;
}

void SoundSystem::reg(const std::string& name, sf::SoundBuffer buf) {
    auto& e = sounds[name];
    e.buf = std::move(buf);
    e.snd.emplace(e.buf);
}

SoundSystem::SoundSystem() {
    reg("karte_legen",  makeTone(480.f,  0.08f, 0.005f, 0.07f));
    reg("karte_zurueck",makeTone(320.f,  0.07f, 0.005f, 0.06f));
    reg("confirm",      makeChord(523.f, 659.f, 0.3f,  0.01f, 0.28f));
    reg("treffer",      makeChord(660.f, 880.f, 0.4f,  0.01f, 0.35f));
    reg("schaden",      makeTone(180.f,  0.35f, 0.005f, 0.30f, 90.f, 0.8f));
    reg("explosiv",     makeNoise(0.35f, 0.005f, 0.30f, 0.9f));
    reg("elektrisch",   makeTone(220.f,  0.25f, 0.005f, 0.10f, 440.f, 0.7f));
    reg("toxisch",      makeChord(130.f, 155.f, 0.4f,  0.01f, 0.38f));
    reg("edel",         makeChord(880.f, 1108.f,0.5f,  0.01f, 0.45f));
    reg("kauf",         makeChord(523.f, 784.f, 0.5f,  0.01f, 0.40f));
    reg("sieg",         makeChord(659.f, 988.f, 0.8f,  0.01f, 0.70f));
    reg("niederlage",   makeTone(220.f,  0.7f,  0.01f, 0.65f, 110.f, 0.8f));
    reg("schild",       makeTone(740.f,  0.25f, 0.01f, 0.22f));
    reg("shop",         makeChord(392.f, 494.f, 0.3f,  0.01f, 0.25f));
    setVolume(masterVolume);
}

void SoundSystem::play(const std::string& name) {
    auto it = sounds.find(name);
    if (it == sounds.end() || !it->second.snd) return;
    it->second.snd->stop();
    it->second.snd->play();
}

void SoundSystem::playReaktion(int typ) {
    switch (typ) {
        case 1: play("explosiv");   break;
        case 2: play("elektrisch"); break;
        case 3: play("toxisch");    break;
        case 5: play("edel");       break;
        default: play("treffer");   break;
    }
}

void SoundSystem::setVolume(float v) {
    masterVolume = v;
    for (auto& [k, e] : sounds) if (e.snd) e.snd->setVolume(v);
}

float SoundSystem::getVolume() const { return masterVolume; }

SoundSystem& sfx() {
    static SoundSystem inst;
    return inst;
}

} // namespace atoms
