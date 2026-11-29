#include <jni.h>
#include <string>
#include "Random.h"

extern "C" JNIEXPORT jstring JNICALL
Java_com_legacy_mobile_MainActivity_nativeEngineStatus(JNIEnv* env, jclass) {
    Random first(12345);
    Random second(12345);
    const bool deterministic = first.nextInt(100000) == second.nextInt(100000);

    const std::string status = deterministic
        ? "LegacyMobile Android\nNative C++ engine bridge active\nLegacy Random core linked and verified\nWorld, gameplay and renderer integration in progress"
        : "LegacyMobile Android\nNative core validation failed";

    return env->NewStringUTF(status.c_str());
}
