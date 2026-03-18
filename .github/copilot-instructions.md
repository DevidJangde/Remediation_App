<!-- Use this file to provide workspace-specific custom instructions to Copilot. -->

# Android Cyber Defense System - Setup Checklist

## Project Setup Tasks

- [x] Clarify Project Requirements - Android app with C++ backend, Kotlin UI, Neo4j sync
- [x] Scaffold the Android Project - Create Gradle-based Android project with JNI support
- [x] Customize Project Structure - Implement cyber threat analysis, graph visualization, real-time API integration
- [x] Configure CMake and NDK - Set up native C++ compilation for Android
- [ ] Install Required Extensions - Kotlin, C++ support in Android Studio
- [ ] Compile the Project - Verify Android SDK, NDK, and CMake configuration
- [ ] Create and Run Task - Build APK and run emulator
- [ ] Launch the Project - Start Android emulator with app deployment
- [x] Ensure Documentation is Complete - README.md with build/deploy instructions

## Project Overview

**Type:** Android Application with C++ Native Backend  
**Language:** Kotlin (UI) + C++ (Core Engine)  
**Framework:** Android SDK, Gradle, JNI, CMake  
**Target:** Android 12+ (API 31+)  
**Key Components:**
- Kotlin Jetpack Compose UI (Dashboard, Graph Visualization, Real-time Threats)
- C++ Native Library (Bayesian Inference, Attack Path Analysis)
- Neo4j Graph Integration via REST API
- WebSocket for Live Threat Updates
- SQLite for Local Caching

## Build Requirements ⚠️ Not Yet Installed

- ❌ Android SDK (API 31+)
- ❌ Android NDK (r23+)  
- ❌ CMake 3.22+
- ✅ Gradle 8.0+ (configured)
- ❌ Java 17+

## Status

**Code**: ✅ Complete (30+ files, 2000+ lines)  
**Build System**: ✅ Configured  
**Prerequisites**: ❌ Not installed

See `SETUP_REQUIREMENTS.md` for installation instructions.

