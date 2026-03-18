# Android Development Environment Setup Checklist
# Print this page and check off each item as you complete it

## Phase 1: Java Installation (5-10 minutes)

**Downloads**:
- [ ] Go to https://www.oracle.com/java/technologies/downloads/#java17
- [ ] Download "Windows x64 Installer" (~180 MB)
- [ ] Accept license agreement

**Installation**:
- [ ] Run installer: `jdk-17_windows-x64_bin.exe`
- [ ] Accept default installation path: `C:\Program Files\Java\jdk-17`
- [ ] Wait for installation to complete (~1-2 minutes)
- [ ] Restart PowerShell/Command Prompt

**Verification**:
- [ ] Run: `java -version`
- [ ] See output: `java version "17.0.x"`
- [ ] ✓ Java is installed correctly!

---

## Phase 2: Android Studio Installation (15-20 minutes)

**Downloads**:
- [ ] Go to https://developer.android.com/studio
- [ ] Click "Download Android Studio"
- [ ] Accept license & download (~1.1 GB)

**Installation**:
- [ ] Run installer: `android-studio-2024.1.1-windows.exe`
- [ ] Select default installation path
- [ ] Accept all components
- [ ] ☑ Android Studio
- [ ] ☑ Android SDK  
- [ ] ☑ Android Virtual Device
- [ ] Wait for installation (3-5 minutes)
- [ ] Check "Start Android Studio"
- [ ] Click Finish

**Initial Setup**:
- [ ] Android Studio launches
- [ ] Accept SDK License Agreement
- [ ] Wait for component downloads (1-2 minutes)
- [ ] Click "Start a new project" or "Next"
- [ ] ✓ Android Studio is ready!

---

## Phase 3: Android SDK Components (15-20 minutes)

**In Android Studio**:

1. **Open SDK Manager**:
   - [ ] File → Settings
   - [ ] Appearance & Behavior → System Settings → Android SDK

2. **Install SDK Platforms** (SDK Platforms tab):
   - [ ] ☑ Android 14 (API 34)
   - [ ] ☑ Android 13 (API 33)
   - [ ] ☑ Android 12 (API 31)
   - [ ] Click Apply
   - [ ] Accept licenses
   - [ ] Download (~1.5 GB takes ~5-10 minutes)

3. **Install SDK Tools** (SDK Tools tab):
   - [ ] ☑ Android SDK Build-Tools 34.0.0
   - [ ] ☑ Android NDK (r23 or later)
   - [ ] ☑ CMake (3.22.1 or later)
   - [ ] ☑ Platform-Tools (adb)
   - [ ] Click Apply
   - [ ] Download (~2 GB takes ~10-15 minutes)

4. **Wait for Installation**:
   - [ ] All downloads complete
   - [ ] All progress bars say "Done"
   - [ ] Click OK

**Verify Installation**:
- [ ] Android Studio displays SDK Manager panel
- [ ] No error messages shown
- [ ] ✓ All SDK components installed!

---

## Phase 4: Environment Variables (3-5 minutes)

**Set Variables**:
- [ ] Press Windows Key + X
- [ ] Click "System" 
- [ ] Click "Advanced System Settings"
- [ ] Click "Environment Variables" button

**Create JAVA_HOME**:
- [ ] Click "New" (under System variables)
- [ ] Variable name: `JAVA_HOME`
- [ ] Variable value: `C:\Program Files\Java\jdk-17`
- [ ] Click OK

**Create ANDROID_HOME**:
- [ ] Click "New" (under System variables)
- [ ] Variable name: `ANDROID_HOME`
- [ ] Variable value: `C:\Users\YourUsername\AppData\Local\Android\Sdk`
- [ ] Replace YourUsername with your Windows login
- [ ] Click OK

**Create ANDROID_SDK_ROOT**:
- [ ] Click "New" (under System variables)
- [ ] Variable name: `ANDROID_SDK_ROOT`
- [ ] Variable value: `C:\Users\YourUsername\AppData\Local\Android\Sdk`
- [ ] Click OK

**Update PATH**:
- [ ] Select existing "Path" variable (under System variables)
- [ ] Click "Edit"
- [ ] Click "New"
- [ ] Add: `C:\Program Files\Java\jdk-17\bin`
- [ ] Click "New"
- [ ] Add: `C:\Users\YourUsername\AppData\Local\Android\Sdk\platform-tools`
- [ ] Click OK on all dialogs

**Close & Reopen PowerShell**:
- [ ] Close current PowerShell window completely
- [ ] Open new PowerShell window
- [ ] ✓ Variables are now active!

---

## Phase 5: Verification (5 minutes)

**Test Java**:
```powershell
java -version
```
- [ ] Shows Java 17.x version info
- [ ] ✓ Java working!

**Test Android SDK**:
```powershell
echo $env:ANDROID_HOME
ls $env:ANDROID_HOME\platforms
ls $env:ANDROID_HOME\ndk
ls $env:ANDROID_HOME\cmake
```
- [ ] Shows SDK path
- [ ] Shows android-31, android-33, android-34
- [ ] Shows NDK version 23.x
- [ ] Shows CMake 3.22.1
- [ ] ✓ Android SDK installed!

**Test ADB**:
```powershell
adb --version
```
- [ ] Shows ADB version 1.0.x
- [ ] ✓ ADB working!

**Run Verification Script**:
- [ ] Navigate to: `C:\Users\david\Desktop\GenAiPro-Android`
- [ ] Run: `.\VERIFY_INSTALLATION.bat`
- [ ] See "ALL PREREQUISITES INSTALLED! ✓"
- [ ] ✓ Everything verified!

---

## Phase 6: Build the App (First Time: 10-15 minutes)

```powershell
cd C:\Users\david\Desktop\GenAiPro-Android

# Build APK
.\gradlew.bat assembleDebug

# First build is slow (~10 minutes) because it:
# - Downloads Gradle
# - Compiles C++ code
# - Compiles Kotlin code
# - Packages APK

# Output: app\build\outputs\apk\debug\app-debug.apk
```

- [ ] Run build command above
- [ ] Wait for completion (first build takes ~10 minutes)
- [ ] See "BUILD SUCCESSFUL" message
- [ ] APK file created at: `app\build\outputs\apk\debug\app-debug.apk`
- [ ] ✓ Build successful!

---

## Phase 7: Deploy to Device (2-5 minutes)

**Install APK**:
```powershell
# Connect Android device via USB
# Or start Android Emulator

# List devices
adb devices

# Install app
adb install app\build\outputs\apk\debug\app-debug.apk

# Launch app
adb shell am start -n com.genaipro.cyber_defense/.MainActivity

# View logs
adb logcat | findstr "CyberDefense"
```

- [ ] Device connected and visible in `adb devices`
- [ ] APK installed successfully
- [ ] App launched on device
- [ ] See app dashboard on screen
- [ ] ✓ App is running!

---

## Troubleshooting Checklist

**If Java won't install**:
- [ ] Check Windows System Requirements: Windows 7+
- [ ] Run installer as Administrator
- [ ] Try removing old Java versions first
- [ ] Restart computer after installation

**If Android Studio won't install**:
- [ ] Check 8+ GB free disk space
- [ ] Disable antivirus during installation
- [ ] Run installer as Administrator
- [ ] Delete `C:\ProgramData\Android` folder and retry

**If SDK won't download**:
- [ ] Check internet connection
- [ ] Try again (SDK Manager retries if interrupted)
- [ ] Check firewall/proxy settings

**If gradle build fails**:
- [ ] Run: `.\gradlew.bat clean`
- [ ] Try again: `.\gradlew.bat assembleDebug`
- [ ] Check ANDROID_HOME environment variable is set

**If APK won't install**:
- [ ] Run: `adb devices` to verify device is connected
- [ ] If device not listed: Enable USB debugging on phone
- [ ] Try: `adb install -r app\build\outputs\apk\debug\app-debug.apk` (reinstall)

---

## Summary

| Step | Status | Time | Notes |
|------|--------|------|-------|
| Java Installation | ☐ | 5-10 min | Required for Gradle |
| Android Studio | ☐ | 15-20 min | Provides SDK Manager |
| SDK Components | ☐ | 15-20 min | Largest download (~3.5 GB) |
| Environment Setup | ☐ | 3-5 min | Critical for build system |
| Verification | ☐ | 5 min | Confirms everything installed |
| **First Build** | ☐ | **10-15 min** | **Longest step** |
| **Deployment** | ☐ | **2-5 min** | **App on device!** |
| **TOTAL TIME** | | **45-75 min** | **Then repeat builds: 2-3 min** |

---

## Quick Commands Reference

```powershell
# Verify everything installed
.\VERIFY_INSTALLATION.bat

# Check environment variables
echo $env:JAVA_HOME
echo $env:ANDROID_HOME

# Check tools version
java -version
adb --version

# Build debug APK
.\gradlew.bat assembleDebug

# Install on device
adb install app\build\outputs\apk\debug\app-debug.apk

# Launch app
adb shell am start -n com.genaipro.cyber_defense/.MainActivity

# View app logs
adb logcat | findstr "CyberDefense"

# Clean and rebuild
.\gradlew.bat clean
.\gradlew.bat assembleDebug
```

---

## Completed! ✓

Once you finish all steps:

- ✅ Java 17 installed & in PATH
- ✅ Android Studio installed & ready
- ✅ SDK, NDK, CMake installed
- ✅ Environment variables configured
- ✅ All tools verified working
- ✅ APK built successfully
- ✅ App running on device/emulator

**Status**: Ready to develop!

Next: See [BUILD_AND_RUN.md](BUILD_AND_RUN.md) for development guide.

---

**Estimated Total Time**: 45-75 minutes  
**Total Download Size**: ~3.5 GB  
**Disk Space Required**: ~8 GB  

**Questions?** See [TROUBLESHOOTING](#troubleshooting-checklist) section above.
