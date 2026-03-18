# Cyber Defense AI - Android App

Advanced threat analysis and attack prediction system for Android with native C++ backend using Bayesian inference and Neo4j integration.

## Features

- **Real-time Threat Analysis**: C++ native engine calculates breach probabilities using Bayesian inference
- **Attack Path Analysis**: Identifies and visualizes potential attack paths between assets
- **Dynamic Risk Scoring**: Combines probability, impact, and exploitability metrics
- **Neural Integration**: Jetpack Compose UI with Material Design 3
- **Neo4j Sync**: REST API integration with graph database backend
- **Offline Capability**: SQLite local caching for threat data
- **JNI Bridge**: Seamless Kotlin-C++ interoperability

## Architecture

```
┌─────────────────────────────────────────────┐
│     Android UI (Jetpack Compose)            │
│  - Dashboard with risk metrics              │
│  - Asset threat visualization               │
│  - Attack graph browser                     │
│  - Settings & configuration                 │
└──────────────────┬──────────────────────────┘
                   │ (JNI)
┌──────────────────▼──────────────────────────┐
│   Native C++ Threat Engine                  │
│  - Bayesian Inference Engine                │
│  - Attack Path Analyzer                     │
│  - Risk Scoring Algorithm                   │
│  - Graph Operations                         │
└──────────────────┬──────────────────────────┘
                   │ (REST API)
┌──────────────────▼──────────────────────────┐
│   Backend Services                          │
│  - Neo4j Graph Database                     │
│  - Python Flask API Server                  │
│  - MongoDB for event logging                │
└─────────────────────────────────────────────┘
```

## Prerequisites & Installation

### 🚀 START HERE: Complete Installation Index

**→ [INSTALLATION_AND_SETUP.md](INSTALLATION_AND_SETUP.md)** ← All guides, quick reference, phased approach

This hub document connects all installation resources. Choose your path:
- **Checklist format** → [INSTALLATION_CHECKLIST.md](INSTALLATION_CHECKLIST.md) (45-75 min)
- **Detailed guide** → [INSTALLATION_GUIDE.md](INSTALLATION_GUIDE.md) (with troubleshooting)
- **Automated checker** → Run `.\VERIFY_INSTALLATION.bat` after installing

### Required Tools

- **Android SDK**: API 31 (Android 12) or higher
- **Android NDK**: r23 or later (for C++ compilation)
- **CMake**: 3.22.1 or higher
- **Java**: JDK 17
- **Gradle**: 8.0+ (auto-downloaded)
- **Android Studio**: Arctic Fox or later (recommended)

**Downloads Required**:
- Java JDK 17: ~180 MB
- Android Studio: ~1.1 GB
- SDK Components: ~2 GB
- Total: **~3.5 GB** | Disk space: **~8 GB** | Time: **45-75 minutes**

## Build Instructions

### 1. Clone Repository

```bash
git clone https://github.com/yourusername/GenAiPro-Android.git
cd GenAiPro-Android
```

### 2. Configure Android SDK Path

Create or update `local.properties`:

```properties
sdk.dir=/path/to/android-sdk
ndk.dir=/path/to/android-ndk
```

### 3. Build APK

```bash
# Debug build
./gradlew assembleDebug

# Release build
./gradlew assembleRelease --bundleRelease
```

### 4. Build Native Library

CMake automatically compiles C++ code during Gradle build:

```bash
# Force clean CMake build
./gradlew clean
./gradlew :app:generateDebugCMakeNoConfigProject
./gradlew :app:configureCMakeDebug
./gradlew :app:buildCMakeDebug
```

## Installation

### Using Android Studio

1. Open project in Android Studio
2. Connect Android device (or start emulator)
3. Click **Run** → **Run 'app'**

### Using Command Line

```bash
# Install APK
adb install build/outputs/apk/debug/app-debug.apk

# Start app
adb shell am start -n com.genaipro.cyber_defense/.MainActivity

# View logs
adb logcat | grep "CyberDefense"
```

## Configuration

### API Endpoint

Edit `app/src/main/java/com/genaipro/cyber_defense/config/Config.kt`:

```kotlin
object ApiConfig {
    const val BASE_URL = "http://192.168.1.100:5000"  // Backend server
    const val WEBSOCKET_URL = "ws://192.168.1.100:8000"
    const val TIMEOUT_MS = 30000L
}
```

### Threat Engine Parameters

Configure native engine in `app/src/main/cpp/CMakeLists.txt`:

```cmake
# Optimization level (0-3)
set(OPTIMIZATION_LEVEL 3)

# Enable NEON for ARM SIMD
option(ENABLE_NEON "Enable ARM NEON optimization" ON)
```

## Project Structure

```
GenAiPro-Android/
├── app/
│   ├── src/
│   │   ├── main/
│   │   │   ├── cpp/              # C++ native code
│   │   │   │   ├── CMakeLists.txt
│   │   │   │   ├── jni_bridge.cpp
│   │   │   │   ├── threat_engine.cpp
│   │   │   │   ├── bayesian_inference.cpp
│   │   │   │   └── attack_path_analyzer.cpp
│   │   │   ├── java/
│   │   │   │   └── com/genaipro/cyber_defense/
│   │   │   │       ├── MainActivity.kt
│   │   │   │       ├── native/
│   │   │   │       ├── viewmodel/
│   │   │   │       ├── data/
│   │   │   │       └── ui/
│   │   │   ├── AndroidManifest.xml
│   │   │   └── res/
│   │   ├── test/
│   │   └── androidTest/
│   ├── build.gradle.kts
│   └── proguard-rules.pro
├── .github/
│   └── copilot-instructions.md
├── build.gradle.kts
├── settings.gradle.kts
└── README.md
```

## C++ Implementation Details

### Threat Engine (threat_engine.cpp)

- **calculateBreachProbability**: Uses vulnerability CVSS scores and asset criticality
- **calculateRiskScore**: Risk = Probability × Impact × Exploitability
- **generateNarrative**: Creates security briefing for assets

### Bayesian Inference (bayesian_inference.cpp)

- Implements Bayes' theorem: P(A|B) = P(B|A) × P(A) / P(B)
- Supports multi-evidence inference with vulnerability chains
- Threat probability calculation under uncertainty

### Attack Path Analyzer (attack_path_analyzer.cpp)

- Graph traversal with DFS for path discovery
- BFS for shortest attack paths
- Risk accumulation along paths

## Testing

### Unit Tests

```bash
./gradlew test
```

### Instrumented Tests (on device)

```bash
./gradlew connectedAndroidTest

# View test results
adb pull /data/data/com.genaipro.cyber_defense/
```

### Native Code Testing

```bash
# Build with debug symbols
./gradlew assembleDebug --debug

# Attach debugger in Android Studio
# Debug → Attach Debugger to Android Process
```

## Performance Optimization

### Native Library Optimization

- **C++20 Features**: Concepts, Ranges, Modules for optimized compilation
- **ARM NEON SIMD**: Vectorized matrix operations for graph analysis
- **Memory Pooling**: Reusable threat engine buffers
- **Function Inlining**: Hot-path JNI bridge functions

### Android App Optimization

- **Jetpack Compose**: Lazy rendering with Modifier composition
- **Flow-based State Management**: Efficient state updates
- **WorkManager**: Background threat analysis scheduling
- **Room Database**: Indexed queries for cached threat data

## Troubleshooting

### Build Errors

**CMake not found**:
```bash
sudo apt-get install cmake  # Linux
brew install cmake          # macOS
```

**NDK compilation errors**:
```bash
# Update NDK
sdkmanager ndk;23.1.7779620

# Check C++ standard
# In CMakeLists.txt: set(CMAKE_CXX_STANDARD 20)
```

**JNI Symbol not found**:
```bash
# Verify symbols in native library
readelf -sD libcyber_defense_jni.so | grep Java
```

### Runtime Issues

**"Unable to load library"**:
- Verify ABI matches device: `adb shell getprop ro.product.cpu.abi`
- Check native library in APK: `unzip -l app-debug.apk | grep .so`

**Poor performance**:
- Enable Release build: `./gradlew installRelease`
- Profile native code: Android Studio → Profiler

## API Integration

### Connected Backend

The app communicates with the Python backend:

```
GET  /api/threat/breach-probability?asset_id=X
POST /api/threat/analyze-paths
GET  /api/reporting/executive-summary
WS   /api/live/threat-updates
```

### Mock Data Mode

For offline testing, the app includes mock assets in `ThreatViewModel`.

## Contributing

Contributions welcome! Please:

1. Fork repository
2. Create feature branch: `git checkout -b feature/name`
3. Commit changes with clear messages
4. Submit pull request

## License

Proprietary - Cyber Defense AI Team

## Support

For issues or questions:
- 📧 support@genaipro.com
- 🐛 Issues: GitHub Issues
- 📚 Docs: See `/docs` folder

---

**Last Updated**: March 19, 2026  
**Version**: 1.0.0-alpha  
**Status**: Active Development
