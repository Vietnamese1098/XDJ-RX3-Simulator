#pragma once

#include <oboe/Oboe.h>
#include <memory>
#include <cstdint>

class AudioEngine final : public oboe::AudioStreamDataCallback {
public:
    AudioEngine() = default;
    ~AudioEngine();

    bool start();
    void stop();
    bool isRunning() const;

    oboe::DataCallbackResult onAudioReady(
        oboe::AudioStream* stream,
        void* audioData,
        int32_t numFrames
    ) override;

private:
    std::shared_ptr<oboe::AudioStream> stream;
    double phase = 0.0;
    double frequency = 440.0;
};
