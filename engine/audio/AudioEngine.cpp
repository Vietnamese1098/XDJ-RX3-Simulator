#include "AudioEngine.h"

#include <cmath>

AudioEngine::~AudioEngine() {
    stop();
}

bool AudioEngine::start() {
    if (stream && stream->getState() == oboe::StreamState::Started) {
        return true;
    }

    oboe::AudioStreamBuilder builder;
    builder.setDirection(oboe::Direction::Output);
    builder.setPerformanceMode(oboe::PerformanceMode::LowLatency);
    builder.setSharingMode(oboe::SharingMode::Shared);
    builder.setFormat(oboe::AudioFormat::Float);
    builder.setChannelCount(oboe::ChannelCount::Stereo);
    builder.setDataCallback(this);

    oboe::Result result = builder.openStream(stream);

    if (result != oboe::Result::OK) {
        stream.reset();
        return false;
    }

    result = stream->requestStart();

    if (result != oboe::Result::OK) {
        stream->close();
        stream.reset();
        return false;
    }

    return true;
}

void AudioEngine::stop() {
    if (stream) {
        stream->requestStop();
        stream->close();
        stream.reset();
    }
}

bool AudioEngine::isRunning() const {
    return stream &&
           stream->getState() == oboe::StreamState::Started;
}

oboe::DataCallbackResult AudioEngine::onAudioReady(
    oboe::AudioStream* audioStream,
    void* audioData,
    int32_t numFrames
) {
    if (!audioData || !audioStream ||
        audioStream->getFormat() != oboe::AudioFormat::Float) {
        return oboe::DataCallbackResult::Stop;
    }

    auto* output = static_cast<float*>(audioData);
    const int32_t channels = audioStream->getChannelCount();
    const double sampleRate = audioStream->getSampleRate();

    constexpr double TWO_PI = 6.28318530717958647692;
    const double phaseStep = TWO_PI * frequency / sampleRate;

    for (int32_t frame = 0; frame < numFrames; ++frame) {
        const float sample = static_cast<float>(0.08 * std::sin(phase));

        phase += phaseStep;
        if (phase >= TWO_PI) {
            phase -= TWO_PI;
        }

        for (int32_t channel = 0; channel < channels; ++channel) {
            output[frame * channels + channel] = sample;
        }
    }

    return oboe::DataCallbackResult::Continue;
}
