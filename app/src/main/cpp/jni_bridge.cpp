#include <jni.h>
#include <string>
#include <vector>
#include <cmath>
#include "threat_engine.h"
#include "bayesian_inference.h"
#include "attack_path_analyzer.h"
#include <android/log.h>

#define LOG_TAG "CyberDefenseJNI"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// Global threat engine instance
ThreatEngine* g_threat_engine = nullptr;
BayesianInferenceEngine* g_inference_engine = nullptr;
AttackPathAnalyzer* g_path_analyzer = nullptr;

extern "C" {

JNIEXPORT jlong JNICALL
Java_com_genaipro_cyber_1defense_native_ThreatEngineJNI_initThreatEngine(
        JNIEnv* env, jclass clazz) {
    LOGI("Initializing threat engine...");
    try {
        g_threat_engine = new ThreatEngine();
        g_inference_engine = new BayesianInferenceEngine();
        g_path_analyzer = new AttackPathAnalyzer(g_inference_engine);
        LOGI("Threat engine initialized successfully");
        return (long)g_threat_engine;
    } catch (const std::exception& e) {
        LOGE("Failed to initialize threat engine: %s", e.what());
        return 0;
    }
}

JNIEXPORT void JNICALL
Java_com_genaipro_cyber_1defense_native_ThreatEngineJNI_destroyThreatEngine(
        JNIEnv* env, jclass clazz, jlong engine_ptr) {
    LOGI("Destroying threat engine...");
    if (g_threat_engine != nullptr) {
        delete g_threat_engine;
        g_threat_engine = nullptr;
    }
    if (g_inference_engine != nullptr) {
        delete g_inference_engine;
        g_inference_engine = nullptr;
    }
    if (g_path_analyzer != nullptr) {
        delete g_path_analyzer;
        g_path_analyzer = nullptr;
    }
}

JNIEXPORT jdouble JNICALL
Java_com_genaipro_cyber_1defense_native_ThreatEngineJNI_calculateBreachProbability(
        JNIEnv* env, jclass clazz, jstring asset_id, jobjectArray vulnerabilities) {
    if (!g_threat_engine || !g_inference_engine) {
        LOGE("Engine not initialized");
        return 0.0;
    }

    const char* asset_c_str = env->GetStringUTFChars(asset_id, nullptr);
    std::string asset(asset_c_str);
    env->ReleaseStringUTFChars(asset_id, asset_c_str);

    int vuln_count = env->GetArrayLength(vulnerabilities);
    std::vector<std::string> vuln_list;

    for (int i = 0; i < vuln_count; i++) {
        jstring vuln_str = (jstring)env->GetObjectArrayElement(vulnerabilities, i);
        const char* vuln_c_str = env->GetStringUTFChars(vuln_str, nullptr);
        vuln_list.push_back(std::string(vuln_c_str));
        env->ReleaseStringUTFChars(vuln_str, vuln_c_str);
        env->DeleteLocalRef(vuln_str);
    }

    double breach_prob = g_threat_engine->calculateBreachProbability(asset, vuln_list);
    LOGI("Breach probability for %s: %.4f", asset.c_str(), breach_prob);
    return breach_prob;
}

JNIEXPORT jobjectArray JNICALL
Java_com_genaipro_cyber_1defense_native_ThreatEngineJNI_analyzeAttackPaths(
        JNIEnv* env, jclass clazz, jstring source_asset, jstring target_asset) {
    if (!g_path_analyzer) {
        LOGE("Path analyzer not initialized");
        return nullptr;
    }

    const char* source_c = env->GetStringUTFChars(source_asset, nullptr);
    const char* target_c = env->GetStringUTFChars(target_asset, nullptr);

    std::vector<std::string> paths = g_path_analyzer->findAttackPaths(
        std::string(source_c), std::string(target_c)
    );

    env->ReleaseStringUTFChars(source_asset, source_c);
    env->ReleaseStringUTFChars(target_asset, target_c);

    jclass stringClass = env->FindClass("java/lang/String");
    jobjectArray result = env->NewObjectArray(paths.size(), stringClass, nullptr);

    for (size_t i = 0; i < paths.size(); i++) {
        jstring path_str = env->NewStringUTF(paths[i].c_str());
        env->SetObjectArrayElement(result, i, path_str);
        env->DeleteLocalRef(path_str);
    }
    env->DeleteLocalRef(stringClass);

    LOGI("Found %zu attack paths from %s to %s", paths.size(), source_c, target_c);
    return result;
}

JNIEXPORT jdouble JNICALL
Java_com_genaipro_cyber_1defense_native_ThreatEngineJNI_calculateRiskScore(
        JNIEnv* env, jclass clazz, jstring asset_id, jdouble probability,
        jdouble impact, jdouble exploitability) {
    if (!g_threat_engine) {
        LOGE("Engine not initialized");
        return 0.0;
    }

    const char* asset_c = env->GetStringUTFChars(asset_id, nullptr);
    std::string asset(asset_c);
    env->ReleaseStringUTFChars(asset_id, asset_c);

    double risk = g_threat_engine->calculateRiskScore(asset, probability, impact, exploitability);
    LOGI("Risk score for %s: %.4f", asset.c_str(), risk);
    return risk;
}

JNIEXPORT jstring JNICALL
Java_com_genaipro_cyber_1defense_native_ThreatEngineJNI_generateThreatNarrative(
        JNIEnv* env, jclass clazz, jstring asset_id, jobjectArray threats) {
    if (!g_threat_engine) {
        LOGE("Engine not initialized");
        return env->NewStringUTF("");
    }

    const char* asset_c = env->GetStringUTFChars(asset_id, nullptr);
    int threat_count = env->GetArrayLength(threats);

    std::vector<std::string> threat_list;
    for (int i = 0; i < threat_count; i++) {
        jstring threat_str = (jstring)env->GetObjectArrayElement(threats, i);
        const char* threat_c = env->GetStringUTFChars(threat_str, nullptr);
        threat_list.push_back(std::string(threat_c));
        env->ReleaseStringUTFChars(threat_str, threat_c);
        env->DeleteLocalRef(threat_str);
    }

    std::string narrative = g_threat_engine->generateNarrative(
        std::string(asset_c), threat_list
    );

    env->ReleaseStringUTFChars(asset_id, asset_c);
    return env->NewStringUTF(narrative.c_str());
}

} // extern "C"
