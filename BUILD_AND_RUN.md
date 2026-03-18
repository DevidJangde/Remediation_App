# Android Build & Run Guide

Quick start guide for building and running the Cyber Defense AI Android app.

## Prerequisites Checklist

Before building, verify you have:

- [ ] **Java JDK 17+** - `java -version`
- [ ] **Android SDK** - API 31+ installed
- [ ] **Android NDK** - r23 or later
- [ ] **CMake** - 3.22.1 or higher
- [ ] **Gradle** - 8.0+ (included via wrapper)

## Windows Setup

### 1. Install Java JDK 17

```powershell
# Download from: https://www.oracle.com/java/technologies/downloads/#java17
# After installation, verify:
java -version
```

Expected output:
```
java version "17.0.x"
Java(TM) SE Runtime Environment
```

### 2. Install Android Studio

1. Download from: https://developer.android.com/studio
2. Run installer (includes Android SDK)
3. Launch Android Studio

### 3. Install SDK Components

In Android Studio:
1. **Settings** → **Appearance & Behavior** → **System Settings** → **Android SDK**
2. SDK Platforms tab:
   - ✓ Android 14 (API 34)
   - ✓ Android 13 (API 33)
   - ✓ Android 12 (API 31)
3. SDK Tools tab:
   - ✓ Android NDK (r23+)
   - ✓ CMake 3.22.1+
   - ✓ Android SDK Build-Tools 34.0.0
4. Click **Apply** and wait for downloads

### 4. Set Environment Variables

**Power User → Edit Environment Variables:**

```
JAVA_HOME = C:\Program Files\Java\jdk-17
ANDROID_HOME = C:\Users\YourUsername\AppData\Local\Android\Sdk
ANDROID_SDK_ROOT = %ANDROID_HOME%
ANDROID_NDK_HOME = %ANDROID_HOME%\ndk\23.1.7779620
```

Then restart PowerShell.

### 5. Verify Setup

```powershell
echo $env:JAVA_HOME
echo $env:ANDROID_HOME
echo $env:ANDROID_NDK_HOME

java -version
```

## Build the Project

### Option 1: Command Line (Windows)

```powershell
cd C:\Users\david\Desktop\GenAiPro-Android

# Download Gradle wrapper (first time only)
# This is done automatically by Gradle

# Build APK
.\gradlew.bat assembleDebug

# Output: app\build\outputs\apk\debug\app-debug.apk
```

### Option 2: Android Studio

1. Open project: **File** → **Open** → `GenAiPro-Android`
2. Wait for Gradle sync
3. **Build** → **Build Bundle(s) / APK(s)** → **Build APK(s)**
4. Output appears in notification

### Option 3: CMake Only (C++ Library)

```powershell
cd app\src\main\cpp

# Build native library
cmake -B build -G "Ninja" -DCMAKE_ANDROID_ABI=arm64-v8a
cmake --build build
```

## Install on Device/Emulator

### Using Android Studio

1. **Run** → **Run 'app'**
2. Select device or start emulator
3. Wait for build and deployment

### Using Command Line

```powershell
# List connected devices
adb devices

# Install APK
adb install app\build\outputs\apk\debug\app-debug.apk

# Launch app
adb shell am start -n com.genaipro.cyber_defense/.MainActivity

# View logs
adb logcat | findstr "CyberDefense"
```

## Troubleshooting

### "gradle: command not found"

```powershell
# Use gradlew instead
.\gradlew.bat assembleDebug
```

### "JAVA_HOME not set"

```powershell
# Set temporarily
$env:JAVA_HOME = "C:\Program Files\Java\jdk-17"

# Or set permanently (Admin PowerShell):
[Environment]::SetEnvironmentVariable("JAVA_HOME", "C:\Program Files\Java\jdk-17", "User")
```

### "SDK location not found"

Create `local.properties`:

```properties
sdk.dir=C:\\Users\\YourUsername\\AppData\\Local\\Android\\Sdk
ndk.dir=C:\\Users\\YourUsername\\AppData\\Local\\Android\\Sdk\\ndk\\23.1.7779620
cmake.dir=C:\\Users\\YourUsername\\AppData\\Local\\Android\\Sdk\\cmake\\3.22.1
```

### CMake compilation error

```powershell
# Clean and rebuild
.\gradlew.bat clean
.\gradlew.bat :app:generateDebugCMakeNoConfigProject
.\gradlew.bat :app:buildCMakeDebug
```

### "Unable to load native library"

1. Verify ABI matches device:
   ```powershell
   adb shell getprop ro.product.cpu.abi
   ```

2. Check APK contents:
   ```powershell
   unzip -l app\build\outputs\apk\debug\app-debug.apk | findstr "*.so"
   ```

3. Ensure `.so` files exist:
   ```powershell
   ls app\build\intermediates\cmake\debug\obj\
   ```

## Build Artifacts

After successful build:

| File | Location | Purpose |
|------|----------|---------|
| APK | `app/build/outputs/apk/debug/app-debug.apk` | Installable app |
| Native Lib | `app/build/intermediates/cmake/debug/obj/arm64-v8a/libcyber_defense_jni.so` | C++ library |
| Symbols | `app/build/intermediates/cxx/debug/arm64-v8a/symbols/` | Debug symbols |

## Performance Build (Release)

```powershell
# Optimized build with ProGuard
.\gradlew.bat assembleRelease

# Output: app\build\outputs\apk\release\app-release.apk
```

**Note:** Release build requires signing key (configure in `app/build.gradle.kts`)

## Common Commands

```powershell
# Clean
.\gradlew.bat clean

# Build only
.\gradlew.bat build

# Run tests
.\gradlew.bat test

# Debug APK
.\gradlew.bat assembleDebug

# Release APK
.\gradlew.bat assembleRelease

# View Gradle tasks
.\gradlew.bat tasks

# Check dependencies
.\gradlew.bat dependencies

# Lint check
.\gradlew.bat lint
```

## Next Steps

1. **Configure Backend**: Edit `app/src/main/java/.../config/Config.kt`
2. **Run Emulator**: Open Android Studio's AVD Manager
3. **Deploy App**: Run on emulator/device
4. **Test Native Code**: Use Android Studio debugger
5. **Customize UI**: Modify Jetpack Compose screens

For detailed documentation, see [README.md](README.md)
