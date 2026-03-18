package com.genaipro.cyber_defense.native

/**
 * JNI bridge to native C++ threat analysis engine
 */
object ThreatEngineJNI {
    companion object {
        init {
            System.loadLibrary("cyber_defense_jni")
        }
    }

    // Initialize native threat engine
    external fun initThreatEngine(): Long

    // Clean up native resources
    external fun destroyThreatEngine(enginePtr: Long)

    // Calculate breach probability for asset with vulnerabilities
    external fun calculateBreachProbability(
        assetId: String,
        vulnerabilities: Array<String>
    ): Double

    // Analyze attack paths between two assets
    external fun analyzeAttackPaths(
        sourceAsset: String,
        targetAsset: String
    ): Array<String>

    // Calculate risk score
    external fun calculateRiskScore(
        assetId: String,
        probability: Double,
        impact: Double,
        exploitability: Double
    ): Double

    // Generate threat narrative
    external fun generateThreatNarrative(
        assetId: String,
        threats: Array<String>
    ): String
}
