package com.genaipro.cyber_defense

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.layout.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp
import androidx.lifecycle.viewmodel.compose.viewModel
import androidx.navigation.NavHostController
import androidx.navigation.compose.NavHost
import androidx.navigation.compose.composable
import androidx.navigation.compose.rememberNavController
import com.genaipro.cyber_defense.ui.screens.*
import com.genaipro.cyber_defense.ui.theme.CyberDefenseTheme
import com.genaipro.cyber_defense.viewmodel.ThreatViewModel
import timber.log.Timber

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        
        // Initialize logging
        if (BuildConfig.DEBUG) {
            Timber.plant(Timber.DebugTree())
        }
        
        setContent {
            CyberDefenseTheme {
                CyberDefenseApp()
            }
        }
    }
}

@Composable
fun CyberDefenseApp() {
    val navController = rememberNavController()
    val threatViewModel: ThreatViewModel = viewModel()

    Surface(
        modifier = Modifier.fillMaxSize(),
        color = MaterialTheme.colorScheme.background
    ) {
        NavHost(
            navController = navController,
            startDestination = "dashboard"
        ) {
            composable("dashboard") {
                DashboardScreen(navController, threatViewModel)
            }
            composable("threat_details/{assetId}") { backStackEntry ->
                val assetId = backStackEntry.arguments?.getString("assetId") ?: ""
                ThreatDetailsScreen(navController, assetId, threatViewModel)
            }
            composable("graph_visualization") {
                GraphVisualizationScreen(navController, threatViewModel)
            }
            composable("settings") {
                SettingsScreen(navController)
            }
        }
    }
}
