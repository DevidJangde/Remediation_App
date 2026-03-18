# 🔧 Java & Android SDK Installation Guide

Complete step-by-step instructions for installing all prerequisites to build the Cyber Defense AI Android app.

---

## 📋 Prerequisites Checklist

- [ ] Download Java JDK 17
- [ ] Install Java JDK 17
- [ ] Verify Java installation
- [ ] Download Android Studio
- [ ] Install Android Studio
- [ ] Install Android SDK (API 34 + 31)
- [ ] Install Android NDK (r23+)
- [ ] Install CMake
- [ ] Set environment variables
- [ ] Verify all tools installed

---

## Part 1: Java JDK 17 Installation

### Step 1: Download Java JDK 17

1. Go to: https://www.oracle.com/java/technologies/downloads/#java17
2. Select **Windows x64 Installer** (for Windows)
   - File name: `jdk-17_windows-x64_bin.exe` (~180 MB)
3. Accept the license agreement
4. Click **Download**

### Step 2: Install Java

1. **Run the installer** (you may need admin rights)
2. **Installation folder**: Accept default `C:\Program Files\Java\jdk-17`
3. **Installation steps**:
   - Welcome → **Next**
   - Custom Setup → Keep defaults → **Next**
   - Destination Folder → Keep default → **Next**
   - Installation → Wait ~2 minutes
   - Summary → **Close**

### Step 3: Verify Java Installation

**Windows PowerShell** (NOT as admin):
```powershell
java -version
```

Expected output:
```
java version "17.0.x"
Java(TM) SE Runtime Environment (build 17.0.x)
Java HotSpot(TM) 64-Bit Server VM (build 17.0.x, mixed mode)
```

✅ If you see this output, Java is installed correctly!

---

## Part 2: Android Studio Installation

### Step 1: Download Android Studio

1. Go to: https://developer.android.com/studio
2. Click **Download Android Studio** (or specific version for your OS)
3. File: `android-studio-2024.1.1-windows.exe` (~1.1 GB)
4. Accept license & download

### Step 2: Install Android Studio

1. **Run installer** (as administrator recommended)
2. **Welcome Screen** → **Next**
3. **Android Studio Components**:
   - ☑ Android Studio
   - ☑ Android SDK
   - ☑ Android Virtual Device
   - Keep all checked → **Next**
4. **Installation Settings**:
   - Installation location: Accept default `C:\Program Files\Android\Android Studio`
   - Start Menu Folder: Accept default → **Install**
5. **Installation Progress** → Wait 3-5 minutes
6. **Completion**:
   - ☑ Start Android Studio → **Finish**

### Step 3: Initial Android Studio Setup

When Android Studio launches for the first time:

1. **Welcome Screen** → **Next**
2. **SDK License Agreement**: Read & accept → **Next**
3. **Download Components**:
   - Will download Android SDK Base Tools
   - Wait for completion (1-2 minutes)
4. **Welcome to Android Studio** → **Start a new Android Studio project** (or **Open**)

✅ Android Studio is now installed!

---

## Part 3: Install Android SDK Components

### Step 1: Open SDK Manager

In Android Studio:
1. **File** → **Settings** (or **Preferences** on macOS)
2. Left sidebar → **Appearance & Behavior** → **System Settings** → **Android SDK**
3. You'll see the **Android SDK** panel

### Step 2: Install SDK Platforms

In the **SDK Platforms** tab:

**Currently Installed**:
- Shows what's already installed

**Available to Install**:
1. ☑ **Android 14 (API 34)** - Latest
2. ☑ **Android 13 (API 33)** - Recent
3. ☑ **Android 12 (API 31)** - Minimum required

Click **Apply** to install selected APIs.

**Storage needed**: ~1.5 GB

### Step 3: Install SDK Tools

Switch to **SDK Tools** tab:

**Make sure these are checked**:
- ☑ **Android SDK Build-Tools 34.0.0** (or latest)
- ☑ **Android NDK** (Side by Side) - Install `r23.2.8568313` or newer
- ☑ **CMake** - Install version `3.22.1` or newer
- ☑ **Android Emulator** (if testing on emulator)
- ☑ **Platform-Tools** (adb, fastboot)
- ☑ **Android SDK Platform-Tools**

**If not visible**:
- Scroll down or check "Show Package Details"

Click **Apply** → **OK** to download (~2 GB)

**Installation Time**: 10-15 minutes (depending on internet)

### Step 4: Verify Installation

After SDK Manager finishes:

**PowerShell**:
```powershell
ls "$env:LOCALAPPDATA\Android\Sdk\platforms" | findstr "android"
ls "$env:LOCALAPPDATA\Android\Sdk\ndk" | findstr "23"
ls "$env:LOCALAPPDATA\Android\Sdk\cmake"
```

Expected output:
```
    Directory: C:\Users\david\AppData\Local\Android\Sdk\platforms
android-31
android-33
android-34

    Directory: C:\Users\Android\Sdk\ndk
23.2.8568313

    Directory: C:\Users\david\AppData\Local\Android\Sdk\cmake\3.22.1
```

✅ if you see the above, SDK components are installed!

---

## Part 4: Set Environment Variables

### Step 1: Open Environment Variables (Windows)

1. **Windows Key + X** → **System**
2. **Advanced System Settings** (left sidebar)
3. **Environment Variables** button (bottom right)

### Step 2: Create New System Variables

In **Environment Variables** dialog:

**Add JAVA_HOME**:
1. **New** button (under System variables)
2. Variable name: `JAVA_HOME`
3. Variable value: `C:\Program Files\Java\jdk-17`
4. **OK**

**Add ANDROID_HOME**:
1. **New** button (under System variables)
2. Variable name: `ANDROID_HOME`
3. Variable value: `C:\Users\YourUsername\AppData\Local\Android\Sdk`
   - Replace `YourUsername` with your Windows login name
4. **OK**

**Add ANDROID_SDK_ROOT** (for CMake):
1. **New** button (under System variables)
2. Variable name: `ANDROID_SDK_ROOT`
3. Variable value: `C:\Users\YourUsername\AppData\Local\Android\Sdk`
4. **OK**

### Step 3: Add to PATH

In **Environment Variables** dialog:

1. Select "**Path**" under System variables
2. Click **Edit**
3. **New** → Add: `C:\Program Files\Java\jdk-17\bin`
4. **New** → Add: `C:\Users\YourUsername\AppData\Local\Android\Sdk\platform-tools`
5. **OK** → **OK** → **OK**

### Step 4: Verify Variables

**Close and reopen PowerShell**, then:

```powershell
echo $env:JAVA_HOME
echo $env:ANDROID_HOME
java -version
adb --version
```

Expected output:
```
C:\Program Files\Java\jdk-17
C:\Users\david\AppData\Local\Android\Sdk
java version "17.0.x"
Android Debug Bridge version 1.0.x
```

✅ All environment variables are set correctly!

---

## Part 5: Verify Complete Installation

Run this PowerShell script to verify everything:

```powershell
# Check Java
Write-Host "=== Java ===" -ForegroundColor Green
java -version 2>&1
Write-Host ""

# Check Android SDK
Write-Host "=== Android SDK ===" -ForegroundColor Green
ls "$env:ANDROID_HOME\platforms" | grep android | Write-Host
Write-Host ""

# Check NDK
Write-Host "=== Android NDK ===" -ForegroundColor Green
ls "$env:ANDROID_HOME\ndk" | Write-Host
Write-Host ""

# Check CMake
Write-Host "=== CMake ===" -ForegroundColor Green
$cmake_path = ls "$env:ANDROID_HOME\cmake" -Directory | Select-Object -Last 1
Write-Host "CMake: $cmake_path"
Write-Host ""

# Check adb
Write-Host "=== ADB (Android Debug Bridge) ===" -ForegroundColor Green
adb --version
Write-Host ""

# Check JAVA_HOME
Write-Host "=== Environment Variables ===" -ForegroundColor Green
Write-Host "JAVA_HOME: $env:JAVA_HOME"
Write-Host "ANDROID_HOME: $env:ANDROID_HOME"
```

Save this as `verify-install.ps1` and run:
```powershell
.\verify-install.ps1
```

---

## Troubleshooting

### Java not found after installation

**Problem**: `java: The term 'java' is not recognized`

**Solution 1**: Restart PowerShell/Command Prompt
```powershell
# Close and reopen PowerShell completely
exit
# Then reopen and try again
java -version
```

**Solution 2**: Manual path configuration
```powershell
# Temporary (session only)
$env:JAVA_HOME = "C:\Program Files\Java\jdk-17"
$env:Path += ";C:\Program Files\Java\jdk-17\bin"
java -version
```

**Solution 3**: Check installation folder
```powershell
# Verify JDK is actually installed
ls "C:\Program Files\Java\"
```

### Android SDK not found

**Problem**: `ANDROID_HOME` not recognized

**Solution**:
```powershell
# Find Android SDK location
ls "$env:LOCALAPPDATA\Android" -Force
# If Sdk folder exists, set variable
$env:ANDROID_HOME = "$env:LOCALAPPDATA\Android\Sdk"
echo $env:ANDROID_HOME
```

### NDK not installed

**Problem**: NDK folder is empty or missing

**Solution**:
1. Open Android Studio
2. **Settings** → **SDK Manager** → **SDK Tools** tab
3. Check **Android NDK (Side by Side)**
4. Install latest version (r23+)
5. Wait for download completion

### CMake not installed

**Problem**: Can't find CMake in SDK

**Solution**:
1. Open Android Studio
2. **Settings** → **SDK Manager** → **SDK Tools** tab  
3. Check **CMake** (3.22.1 or later)
4. Click **Apply** and wait for installation

---

## Quick Reference

| Tool | Location | Verify Command |
|------|----------|-----------------|
| **Java JDK** | `C:\Program Files\Java\jdk-17` | `java -version` |
| **Android SDK** | `C:\Users\YourName\AppData\Local\Android\Sdk` | `ls $env:ANDROID_HOME` |
| **NDK** | `{SDK}\ndk\23.x.x` | `ls $env:ANDROID_HOME\ndk` |
| **CMake** | `{SDK}\cmake\3.22.1` | `ls $env:ANDROID_HOME\cmake` |
| **Android Studio** | `C:\Program Files\Android\Android Studio` | Run Android Studio shortcut |
| **ADB** | `{SDK}\platform-tools\adb.exe` | `adb --version` |

---

## Environment Variables Reference

**Windows Environment Variables to Set**:

```properties
# Java
JAVA_HOME=C:\Program Files\Java\jdk-17

# Android
ANDROID_HOME=C:\Users\YourUsername\AppData\Local\Android\Sdk
ANDROID_SDK_ROOT=%ANDROID_HOME%
ANDROID_NDK_HOME=%ANDROID_HOME%\ndk\23.2.8568313

# Add to PATH
PATH=%PATH%;%JAVA_HOME%\bin;%ANDROID_HOME%\platform-tools
```

---

## Installation Time Estimate

| Step | Time |
|------|------|
| Download Java JDK | 5 min |
| Install Java JDK | 2 min |
| Download Android Studio | 10 min |
| Install Android Studio | 5 min |
| Configure Android Studio | 2 min |
| Download SDK components | 10-15 min |
| Set environment variables | 3 min |
| **Total** | **35-45 minutes** |

---

## After Installation

Once everything is installed and verified:

```powershell
cd C:\Users\david\Desktop\GenAiPro-Android

# Run setup checker
.\QUICK_START.bat

# Build the app
.\gradlew.bat assembleDebug

# Wait 5-10 minutes for first build
# Then deploy:
adb install app\build\outputs\apk\debug\app-debug.apk
adb shell am start -n com.genaipro.cyber_defense/.MainActivity
```

---

## Common Issues & Solutions

### "Failed to install NDK"
- **Cause**: Insufficient disk space
- **Fix**: Free up 2-3 GB and try again

### "CMake version mismatch"
- **Cause**: Old CMake version
- **Fix**: Install 3.22.1+ via SDK Manager

### "adb not found"
- **Cause**: Platform-tools not in PATH
- **Fix**: Add `%ANDROID_HOME%\platform-tools` to PATH

### Build fails with "No JDK found"
- **Cause**: JAVA_HOME not set
- **Fix**: Verify JAVA_HOME environment variable

---

## Next Steps

1. ✅ Follow this guide to install Java & Android SDK
2. ✅ Verify installation with provided scripts
3. ⏭️ Run `./gradlew.bat assembleDebug` in `GenAiPro-Android` folder
4. ⏭️ Deploy APK to device: `adb install app\build\outputs\apk\debug\app-debug.apk`
5. ⏭️ Launch app and test features

---

**Estimated Total Time**: 45 minutes for complete installation  
**Total Download Size**: ~3.5 GB (Java + Android Studio + SDK + NDK + CMake)  
**Disk Space Required**: ~8 GB free

**Need help?** Check the troubleshooting section or run `.\verify-install.ps1` to identify issues.
