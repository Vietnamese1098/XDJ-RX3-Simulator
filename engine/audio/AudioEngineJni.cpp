#include <jni.h>
#include <memory>

#include "AudioEngine.h"

static std::unique_ptr<AudioEngine> gAudioEngine;

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_pioneer_xdjrx3_MainActivity_nativeStartAudio(
    JNIEnv*, jobject
) {
    if (!gAudioEngine) {
        gAudioEngine = std::make_unique<AudioEngine>();
    }

    return gAudioEngine->start() ? JNI_TRUE : JNI_FALSE;
}

extern "C"
JNIEXPORT void JNICALL
Java_com_pioneer_xdjrx3_MainActivity_nativeStopAudio(
    JNIEnv*, jobject
) {
    if (gAudioEngine) {
        gAudioEngine->stop();
        gAudioEngine.reset();
    }
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_pioneer_xdjrx3_MainActivity_nativeIsAudioRunning(
    JNIEnv*, jobject
) {
    return (gAudioEngine && gAudioEngine->isRunning())
        ? JNI_TRUE : JNI_FALSE;
}
