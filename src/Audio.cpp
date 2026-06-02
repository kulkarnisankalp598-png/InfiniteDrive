#include "Audio.hpp"
#include <cmath>

AudioManager::AudioManager() {
    InitAudioDevice();
    m_ready = IsAudioDeviceReady();
}

AudioManager::~AudioManager() {
    CloseAudioDevice();
}

void AudioManager::update(float speed, float maxSpeed,
                           bool braking, bool boosting) {
    // Placeholder — add sound files later
    // e.g. SetSoundPitch(engineSound, 0.8f + (speed/maxSpeed)*1.4f);
}