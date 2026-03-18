package com.genaipro.cyber_defense.viewmodel

import androidx.lifecycle.ViewModel
import androidx.lifecycle.viewModelScope
import com.genaipro.cyber_defense.data.model.Asset
import com.genaipro.cyber_defense.data.model.Threat
import com.genaipro.cyber_defense.data.model.ThreatLevel
import com.genaipro.cyber_defense.native.ThreatEngineJNI
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.asStateFlow
import kotlinx.coroutines.launch
import timber.log.Timber

data class ThreatAnalysisState(
    val assets: List<Asset> = emptyList(),
    val threats: List<Threat> = emptyList(),
    val isLoading: Boolean = false,
    val errorMessage: String? = null,
    val selectedAsset: Asset? = null
)

class ThreatViewModel : ViewModel() {
    private val _state = MutableStateFlow(ThreatAnalysisState())
    val state: StateFlow<ThreatAnalysisState> = _state.asStateFlow()

    private var enginePtr: Long = 0

    init {
        initializeEngine()
        loadMockAssets()
    }

    private fun initializeEngine() {
        try {
            enginePtr = ThreatEngineJNI.initThreatEngine()
            Timber.i("Threat engine initialized: $enginePtr")
        } catch (e: Exception) {
            Timber.e(e, "Failed to initialize threat engine")
            _state.value = _state.value.copy(
                errorMessage = "Failed to initialize threat engine: ${e.message}"
            )
        }
    }

    fun loadMockAssets() {
        viewModelScope.launch {
            _state.value = _state.value.copy(isLoading = true)
            try {
                // Mock assets for demonstration
                val mockAssets = listOf(
                    Asset(
                        id = "app_server_1",
                        name = "Main App Server",
                        type = "SERVER",
                        criticality = 0.95,
                        vulnerabilities = listOf("CVE-2024-001", "Auth-Bypass"),
                        breachProbability = 0.0
                    ),
                    Asset(
                        id = "db_server_1",
                        name = "Primary Database",
                        type = "DATABASE",
                        criticality = 1.0,
                        vulnerabilities = listOf("SQLi-Vuln", "SQLi-XPath"),
                        breachProbability = 0.0
                    ),
                    Asset(
                        id = "web_app_1",
                        name = "Web Application",
                        type = "WEB_APP",
                        criticality = 0.85,
                        vulnerabilities = listOf("XSS", "CSRF"),
                        breachProbability = 0.0
                    ),
                    Asset(
                        id = "firewall_1",
                        name = "Main Firewall",
                        type = "FIREWALL",
                        criticality = 0.9,
                        vulnerabilities = listOf(),
                        breachProbability = 0.0
                    )
                )

                // Calculate breach probabilities
                val assetsWithProbabilities = mockAssets.map { asset ->
                    val breachProb = if (enginePtr != 0L) {
                        try {
                            ThreatEngineJNI.calculateBreachProbability(
                                asset.id,
                                asset.vulnerabilities.toTypedArray()
                            )
                        } catch (e: Exception) {
                            Timber.e(e, "Failed to calculate breach probability for ${asset.id}")
                            0.35
                        }
                    } else {
                        0.35
                    }
                    asset.copy(breachProbability = breachProb)
                }

                _state.value = _state.value.copy(
                    assets = assetsWithProbabilities,
                    isLoading = false
                )
            } catch (e: Exception) {
                Timber.e(e, "Error loading assets")
                _state.value = _state.value.copy(
                    errorMessage = "Error loading assets: ${e.message}",
                    isLoading = false
                )
            }
        }
    }

    fun analyzeAssetThreats(assetId: String) {
        viewModelScope.launch {
            try {
                val asset = _state.value.assets.find { it.id == assetId } ?: return@launch
                
                _state.value = _state.value.copy(
                    selectedAsset = asset,
                    isLoading = true
                )

                if (enginePtr != 0L) {
                    try {
                        val narrative = ThreatEngineJNI.generateThreatNarrative(
                            assetId,
                            asset.vulnerabilities.toTypedArray()
                        )
                        Timber.i("Generated narrative for $assetId")
                    } catch (e: Exception) {
                        Timber.e(e, "Failed to generate narrative for $assetId")
                    }
                }

                _state.value = _state.value.copy(isLoading = false)
            } catch (e: Exception) {
                Timber.e(e, "Error analyzing asset threats")
            }
        }
    }

    fun analyzeAttackPaths(sourceAssetId: String, targetAssetId: String) {
        viewModelScope.launch {
            try {
                if (enginePtr != 0L) {
                    val paths = ThreatEngineJNI.analyzeAttackPaths(
                        sourceAssetId,
                        targetAssetId
                    )
                    Timber.i("Found ${paths.size} attack paths from $sourceAssetId to $targetAssetId")
                }
            } catch (e: Exception) {
                Timber.e(e, "Error analyzing attack paths")
            }
        }
    }

    override fun onCleared() {
        if (enginePtr != 0L) {
            try {
                ThreatEngineJNI.destroyThreatEngine(enginePtr)
                Timber.i("Threat engine destroyed")
            } catch (e: Exception) {
                Timber.e(e, "Error destroying threat engine")
            }
        }
        super.onCleared()
    }
}
