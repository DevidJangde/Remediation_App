package com.genaipro.cyber_defense.data.model

enum class ThreatLevel {
    LOW,
    MEDIUM,
    HIGH,
    CRITICAL
}

enum class AssetType {
    SERVER,
    DATABASE,
    WEB_APP,
    FIREWALL,
    ENDPOINT,
    NETWORK
}

data class Asset(
    val id: String,
    val name: String,
    val type: String,
    val criticality: Double,
    val vulnerabilities: List<String>,
    val breachProbability: Double
) {
    fun getThreatLevel(): ThreatLevel = when {
        breachProbability >= 0.8 -> ThreatLevel.CRITICAL
        breachProbability >= 0.6 -> ThreatLevel.HIGH
        breachProbability >= 0.4 -> ThreatLevel.MEDIUM
        else -> ThreatLevel.LOW
    }
}

data class Threat(
    val id: String,
    val name: String,
    val description: String,
    val severity: ThreatLevel,
    val probability: Double,
    val affectedAssets: List<String>,
    val mitigations: List<String>
)

data class AttackPath(
    val id: String,
    val source: String,
    val target: String,
    val nodes: List<String>,
    val probability: Double,
    val riskScore: Double
)

data class Vulnerability(
    val id: String,
    val cveId: String,
    val title: String,
    val cvssScore: Double,
    val affectedAssets: List<String>,
    val exploitable: Boolean
)

data class SecurityMetrics(
    val overallRiskScore: Double,
    val criticalCount: Int,
    val highCount: Int,
    val mediumCount: Int,
    val lowCount: Int,
    val averageBreachProbability: Double
)
