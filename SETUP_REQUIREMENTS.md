# ⚠️ Prerequisites Required to Run

The Android app has been created successfully, but **requires development tools to be installed** before it can be built and run.

## Current Status

✅ **Project Created**: Full source code, Kotlin UI, C++ native library  
✅ **Gradle Config**: Build system configured for Android  
✅ **Build Scripts**: Setup helpers created  
❌ **Java**: Not installed  
❌ **Android SDK**: Not configured  
❌ **Android NDK**: Not installed  
❌ **CMake**: Not detected  

---

## What You Need to Install

### 1. **Java JDK 17** (Required)

**Download**: https://www.oracle.com/java/technologies/downloads/#java17

- Select "Windows x64 Installer"
- Install to default location: `C:\Program Files\Java\jdk-17`
- **Verify installation**:
  ```powershell
  java -version
  ```

### 2. **Android Studio** (Required)

**Download**: https://developer.android.com/studio

This includes:
- Android SDK (API 31+)
- SDK Manager for tools
- Emulator for testing

**Installation**:
1. Run installer and follow prompts
2. Accept default SDK location
3. Wait for initial SDK download (~2 GB)

### 3. **Android SDK Components**

Via Android Studio (**Settings** → **SDK Manager**):

- ✅ Android API 34 (latest)
- ✅ Android API 31 (minimum)
- ✅ Build-Tools 34.0.0
- ✅ Android NDK (r23 or r24)
- ✅ CMake 3.22.1+
- ✅ Platform-tools (adb)

Click **Apply** and download (~1-2 GB total)

### 4. **Environment Variables** (Windows)

After Java installation, add to Windows PATH:

**Windows Settings**:
1. **Win + X** → "Edit environment variables"
2. **Environment Variables** button
3. **User variables** → **New**:
   - Variable: `JAVA_HOME`
   - Value: `C:\Program Files\Java\jdk-17`
4. **System variables** → **Path** → **Edit** → **New**:
   - Add: `C:\Program Files\Java\jdk-17\bin`
5. **OK** and restart PowerShell

**Verify**:
```powershell
java -version
echo $env:JAVA_HOME
```

---

## Building the App

Once all prerequisites are installed:

### Option A: Command Line

```powershell
cd C:\Users\david\Desktop\GenAiPro-Android

# Build debug APK
.\gradlew.bat assembleDebug

# Build release APK
.\gradlew.bat assembleRelease

# Output appears in:
# app\build\outputs\apk\debug\app-debug.apk
```

### Option B: Android Studio

1. **File** → **Open** → Select `GenAiPro-Android` folder
2. Wait for Gradle sync (bottom-right status)
3. **Build** → **Make Project**
4. **Run** → **Run 'app'** → Select emulator/device

### Option C: Emulator Only (No Device)

```powershell
# Create Android emulator
"$ANDROID_HOME\emulator\emulator" -avd Pixel_6_API_34 &

# Wait ~30 seconds for emulator to boot, then:
.\gradlew.bat installDebug
adb shell am start -n com.genaipro.cyber_defense/.MainActivity
```

---

## Expected Build Output

After successful build, you'll have:

```
app/build/outputs/
├── apk/
│   ├── debug/
│   │   └── app-debug.apk      ← Install on device
│   └── release/
│       └── app-release.apk
└── bundle/
    └── app-release.aab         ← For Play Store
```

---

## Installation on Device

```powershell
# List connected devices/emulators
adb devices

# Install APK
adb install app\build\outputs\apk\debug\app-debug.apk

# Launch app
adb shell am start -n com.genaipro.cyber_defense/.MainActivity

# View real-time logs
adb logcat | findstr "CyberDefense"

# Uninstall when done
adb uninstall com.genaipro.cyber_defense
```

---

## Project Files Created

```
GenAiPro-Android/
├── app/
│   ├── src/main/cpp/                    # C++ native code
│   │   ├── threat_engine.cpp
│   │   ├── bayesian_inference.cpp
│   │   ├── attack_path_analyzer.cpp
│   │   └── jni_bridge.cpp
│   ├── src/main/java/                   # Kotlin source
│   │   └── com/genaipro/cyber_defense/
│   │       ├── MainActivity.kt
│   │       ├── viewmodel/ThreatViewModel.kt
│   │       ├── ui/screens/DashboardScreen.kt
│   │       └── ...
│   ├── build.gradle.kts                 # Android build config
│   └── src/main/AndroidManifest.xml
├── build.gradle.kts                     # Root gradle
├── settings.gradle.kts                  # Project settings
├── gradle/wrapper/                      # Gradle wrapper for builds
├── gradlew.bat                          # Build script (Windows)
├── README.md                            # Project overview
├── BUILD_AND_RUN.md                     # Detailed build guide
├── SETUP_REQUIREMENTS.md                # This file
├── QUICK_START.bat                      # Setup checker
└── .gitignore
```

---

## Troubleshooting

### "Java not found"

```powershell
# Set JAVA_HOME directly in PowerShell session:
$env:JAVA_HOME = "C:\Program Files\Java\jdk-17"

# Or set permanently (Admin PowerShell):
[Environment]::SetEnvironmentVariable("JAVA_HOME", "C:\Program Files\Java\jdk-17", "User")
```

### "ANDROID_HOME not set"

After installing Android Studio:

```powershell
$env:ANDROID_HOME = "$env:LOCALAPPDATA\Android\Sdk"
```

### "CMake not found during build"

Install via Android Studio:
- **Settings** → **SDK Manager**
- **SDK Tools** tab
- ✅ **CMake** (3.22.1 or later)
- Click **OK**

### Build fails with "NDK not found"

In `app/build.gradle.kts`, the NDK version is specified. Ensure it's installed:
- **Android Studio** → **Settings** → **SDK Manager**
- **SDK Tools** → **NDK (Side by Side)**
- Install r23 or r24

---

## Next Steps After Build

1. ✅ **Install Prerequisites** (Java, SDK, NDK, CMake)
2. ✅ **Set Environment Variables**
3. ✅ **Run QUICK_START.bat** to verify settings
4. ✅ **Build APK** with `gradlew.bat assembleDebug`
5. ✅ **Test on Emulator** or physical device
6. ✅ **Configure Backend API** (edit Config.kt)
7. ✅ **Deploy to Play Store** (optional)

---

## Resources

- 📚 [Android Studio Setup Guide](https://developer.android.com/studio/install)
- 📚 [Android NDK Documentation](https://developer.android.com/ndk)
- 📚 [Gradle Documentation](https://gradle.org/learn-gradle/)
- 🎥 [JNI Tutorial](https://docs.oracle.com/en/java/javase/17/docs/specs/jni/design.html)

---

## Support

For build issues:
1. Check **BUILD_AND_RUN.md** for detailed troubleshooting
2. Run `./gradlew tasks` to see available commands
3. Check Android Studio's **Build** → **Clean Project** if issues persist

**Current Progress**: Source code ready | **Next**: Install prerequisites | **Then**: Build & Run

---

**Estimated Installation Time**: 30-45 minutes  
**Download Size**: ~3-4 GB for SDK + NDK + CMake
