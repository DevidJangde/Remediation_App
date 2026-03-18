package com.genaipro.cyber_defense.ui.screens

import androidx.compose.foundation.background
import androidx.compose.foundation.clickable
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.*
import androidx.compose.material3.*
import androidx.compose.runtime.Composable
import androidx.compose.runtime.collectAsState
import androidx.compose.runtime.getValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import androidx.navigation.NavHostController
import com.genaipro.cyber_defense.data.model.Asset
import com.genaipro.cyber_defense.data.model.ThreatLevel
import com.genaipro.cyber_defense.viewmodel.ThreatViewModel

@Composable
fun DashboardScreen(
    navController: NavHostController,
    viewModel: ThreatViewModel
) {
    val state by viewModel.state.collectAsState()

    Scaffold(
        topBar = {
            TopAppBar(
                title = {
                    Text(
                        "Cyber Defense AI",
                        fontSize = 24.sp,
                        fontWeight = FontWeight.Bold,
                        color = Color.White
                    )
                },
                navigationIcon = {
                    Icon(Icons.Default.Shield, contentDescription = "Shield", tint = Color.White)
                },
                actions = {
                    IconButton(onClick = { navController.navigate("settings") }) {
                        Icon(Icons.Default.Settings, contentDescription = "Settings", tint = Color.White)
                    }
                },
                colors = TopAppBarDefaults.topAppBarColors(
                    containerColor = Color(0xFF1F1F1F)
                )
            )
        }
    ) { innerPadding ->
        LazyColumn(
            modifier = Modifier
                .fillMaxSize()
                .padding(innerPadding)
                .background(Color(0xFF121212))
        ) {
            // Summary Cards
            item {
                RiskSummarySection(state.assets)
                Spacer(modifier = Modifier.height(16.dp))
            }

            // Assets List
            item {
                Text(
                    "Protected Assets",
                    modifier = Modifier.padding(16.dp),
                    fontSize = 18.sp,
                    fontWeight = FontWeight.Bold,
                    color = Color.White
                )
            }

            items(state.assets) { asset ->
                AssetCard(
                    asset = asset,
                    onItemClick = {
                        viewModel.analyzeAssetThreats(asset.id)
                        navController.navigate("threat_details/${asset.id}")
                    }
                )
            }

            // Action Buttons
            item {
                Row(
                    modifier = Modifier
                        .fillMaxWidth()
                        .padding(16.dp),
                    horizontalArrangement = Arrangement.spacedBy(8.dp)
                ) {
                    Button(
                        onClick = { navController.navigate("graph_visualization") },
                        modifier = Modifier
                            .weight(1f)
                            .height(48.dp),
                        colors = ButtonDefaults.buttonColors(
                            containerColor = Color(0xFF6200EE)
                        )
                    ) {
                        Icon(Icons.Default.NetworkCheck, contentDescription = "Graph")
                        Spacer(modifier = Modifier.width(8.dp))
                        Text("Attack Graph")
                    }
                    
                    Button(
                        onClick = { },
                        modifier = Modifier
                            .weight(1f)
                            .height(48.dp),
                        colors = ButtonDefaults.buttonColors(
                            containerColor = Color(0xFF03DAC6)
                        )
                    ) {
                        Icon(Icons.Default.Refresh, contentDescription = "Refresh")
                        Spacer(modifier = Modifier.width(8.dp))
                        Text("Refresh")
                    }
                }
            }
        }
    }
}

@Composable
fun RiskSummarySection(assets: List<Asset>) {
    val criticalCount = assets.count { it.getThreatLevel() == ThreatLevel.CRITICAL }
    val highCount = assets.count { it.getThreatLevel() == ThreatLevel.HIGH }
    val avgRisk = if (assets.isNotEmpty()) {
        assets.map { it.breachProbability }.average()
    } else {
        0.0
    }

    Row(
        modifier = Modifier
            .fillMaxWidth()
            .padding(16.dp),
        horizontalArrangement = Arrangement.spacedBy(8.dp)
    ) {
        SummaryCard(
            title = "Critical",
            value = criticalCount.toString(),
            color = Color(0xFFFF6B6B),
            modifier = Modifier.weight(1f)
        )
        SummaryCard(
            title = "High",
            value = highCount.toString(),
            color = Color(0xFFFFD93D),
            modifier = Modifier.weight(1f)
        )
        SummaryCard(
            title = "Avg Risk",
            value = String.format("%.1f%%", avgRisk * 100),
            color = Color(0xFF6BCB77),
            modifier = Modifier.weight(1f)
        )
    }
}

@Composable
fun SummaryCard(
    title: String,
    value: String,
    color: Color,
    modifier: Modifier = Modifier
) {
    Card(
        modifier = modifier
            .height(100.dp)
            .background(Color(0xFF1F1F1F)),
        colors = CardDefaults.cardColors(containerColor = Color(0xFF2A2A2A))
    ) {
        Column(
            modifier = Modifier
                .fillMaxSize()
                .padding(12.dp),
            horizontalAlignment = Alignment.CenterHorizontally,
            verticalArrangement = Arrangement.Center
        ) {
            Text(
                title,
                color = Color.Gray,
                fontSize = 12.sp
            )
            Text(
                value,
                color = color,
                fontSize = 24.sp,
                fontWeight = FontWeight.Bold
            )
        }
    }
}

@Composable
fun AssetCard(
    asset: Asset,
    onItemClick: () -> Unit
) {
    Card(
        modifier = Modifier
            .fillMaxWidth()
            .padding(horizontal = 16.dp, vertical = 8.dp)
            .clickable(onClick = onItemClick),
        colors = CardDefaults.cardColors(containerColor = Color(0xFF2A2A2A))
    ) {
        Row(
            modifier = Modifier
                .fillMaxWidth()
                .padding(16.dp),
            horizontalArrangement = Arrangement.SpaceBetween,
            verticalAlignment = Alignment.CenterVertically
        ) {
            Column(modifier = Modifier.weight(1f)) {
                Text(
                    asset.name,
                    color = Color.White,
                    fontWeight = FontWeight.Bold,
                    fontSize = 16.sp
                )
                Text(
                    asset.type,
                    color = Color.Gray,
                    fontSize = 12.sp
                )
            }

            Column(
                horizontalAlignment = Alignment.End
            ) {
                val threatColor = when (asset.getThreatLevel()) {
                    ThreatLevel.CRITICAL -> Color(0xFFFF6B6B)
                    ThreatLevel.HIGH -> Color(0xFFFFD93D)
                    ThreatLevel.MEDIUM -> Color(0xFF4ECDC4)
                    ThreatLevel.LOW -> Color(0xFF95E1D3)
                }

                Text(
                    asset.getThreatLevel().name,
                    color = threatColor,
                    fontWeight = FontWeight.Bold,
                    fontSize = 12.sp
                )
                Text(
                    String.format("%.1f%%", asset.breachProbability * 100),
                    color = threatColor,
                    fontSize = 14.sp,
                    fontWeight = FontWeight.Bold
                )
            }
        }
    }
}
