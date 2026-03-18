# 📚 Installation & Setup Guides

Complete documentation for getting the Cyber Defense AI Android app up and running.

---

## 🚀 Quick Start Path

Choose your learning style:

### 🎯 **For "Just Tell Me What To Do" People**
**→ Start with:** [INSTALLATION_CHECKLIST.md](INSTALLATION_CHECKLIST.md)
- Simple checkboxes for each step
- Exact paths to enter
- Estimated time for each phase
- Quick commands to verify

### 📖 **For "I Want to Understand" People**
**→ Start with:** [INSTALLATION_GUIDE.md](INSTALLATION_GUIDE.md)
- Detailed explanations of each tool
- Troubleshooting for common issues
- Why each step is necessary
- Screenshots concept (text-based instructions)

### 🔧 **For "Let Me Verify My Setup" People**
**→ Run:** [VERIFY_INSTALLATION.bat](VERIFY_INSTALLATION.bat)
- Checks if everything is installed
- Shows versions of each tool
- Identifies what's missing
- Run this after installing

---

## 📋 Document Index

### Installation Documents

| Document | Purpose | Time | Audience |
|----------|---------|------|----------|
| **INSTALLATION_CHECKLIST.md** | Step-by-step with checkboxes | 45-75 min | Everyone starting out |
| **INSTALLATION_GUIDE.md** | Detailed guide with explanations | 45-75 min | Those wanting to understand |
| **VERIFY_INSTALLATION.bat** | Automated verification script | 5 min | After you've installed |

### Build & Run Documents

| Document | Purpose | Audience |
|----------|---------|----------|
| **BUILD_AND_RUN.md** | Step-by-step build instructions | Developers |
| **SETUP_REQUIREMENTS.md** | Prerequisites overview | New users |
| **README.md** | Complete project documentation | Everyone |
| **PROJECT_STATUS.md** | Current project status | Project managers |

### Development Documents

| Document | Purpose | Audience |
|----------|---------|----------|
| **FILE_INVENTORY.md** | Complete file listing | Developers |
| **QUICK_START.bat** | Quick environment checker | Developers |

---

## 🎯 Installation Phases

### Phase 1: Java Installation (5-10 minutes)
- **Guide**: [INSTALLATION_GUIDE.md - Part 1](INSTALLATION_GUIDE.md#part-1-java-jdk-17-installation)
- **Checklist**: [INSTALLATION_CHECKLIST.md - Phase 1](INSTALLATION_CHECKLIST.md#phase-1-java-installation-5-10-minutes)
- **Download**: https://www.oracle.com/java/technologies/downloads/#java17
- **File**: `jdk-17_windows-x64_bin.exe` (~180 MB)
- **Install Path**: `C:\Program Files\Java\jdk-17`

### Phase 2: Android Studio Installation (15-20 minutes)
- **Guide**: [INSTALLATION_GUIDE.md - Part 2](INSTALLATION_GUIDE.md#part-2-android-studio-installation)
- **Checklist**: [INSTALLATION_CHECKLIST.md - Phase 2](INSTALLATION_CHECKLIST.md#phase-2-android-studio-installation-15-20-minutes)
- **Download**: https://developer.android.com/studio
- **File**: `android-studio-2024.1.1-windows.exe` (~1.1 GB)
- **Install Path**: `C:\Program Files\Android\Android Studio`

### Phase 3: Android SDK Components (15-20 minutes)
- **Guide**: [INSTALLATION_GUIDE.md - Part 3](INSTALLATION_GUIDE.md#part-3-install-android-sdk-components)
- **Checklist**: [INSTALLATION_CHECKLIST.md - Phase 3](INSTALLATION_CHECKLIST.md#phase-3-android-sdk-components-15-20-minutes)
- **Tool**: Android Studio SDK Manager
- **Components**:
  - Android API 34, 33, 31
  - Android NDK (r23+)
  - CMake (3.22.1+)
  - Build-Tools 34.0.0
- **Download Size**: ~2 GB

### Phase 4: Environment Variables (3-5 minutes)
- **Guide**: [INSTALLATION_GUIDE.md - Part 4](INSTALLATION_GUIDE.md#part-4-set-environment-variables)
- **Checklist**: [INSTALLATION_CHECKLIST.md - Phase 4](INSTALLATION_CHECKLIST.md#phase-4-environment-variables-3-5-minutes)
- **Variables to Set**:
  - `JAVA_HOME` = `C:\Program Files\Java\jdk-17`
  - `ANDROID_HOME` = `C:\Users\YourName\AppData\Local\Android\Sdk`
  - `PATH` += Java and platform-tools directories

### Phase 5: Verification (5 minutes)
- **Script**: [VERIFY_INSTALLATION.bat](VERIFY_INSTALLATION.bat)
- **Manual Commands**:
  ```powershell
  java -version
  adb --version
  .\VERIFY_INSTALLATION.bat
  ```

### Phase 6: First Build (10-15 minutes)
- **Guide**: [BUILD_AND_RUN.md](#build-the-project)
- **Command**: `.\gradlew.bat assembleDebug`
- **Output**: `app\build\outputs\apk\debug\app-debug.apk`

### Phase 7: Deploy to Device (2-5 minutes)
- **Commands**:
  ```powershell
  adb install app\build\outputs\apk\debug\app-debug.apk
  adb shell am start -n com.genaipro.cyber_defense/.MainActivity
  ```

---

## 🚨 Common Issues & Solutions

| Issue | Solution | Document |
|-------|----------|----------|
| "Java not found" | Install JDK 17, add to PATH | [INSTALLATION_GUIDE.md - Troubleshooting](INSTALLATION_GUIDE.md#troubleshooting) |
| "ANDROID_HOME not set" | Set environment variable | [INSTALLATION_GUIDE.md - Part 4](INSTALLATION_GUIDE.md#part-4-set-environment-variables) |
| "NDK not installed" | Install via Android Studio SDK Manager | [INSTALLATION_GUIDE.md - Part 3](INSTALLATION_GUIDE.md#step-3-install-sdk-tools) |
| "Build fails" | Run `.\gradlew.bat clean` first | [BUILD_AND_RUN.md - Troubleshooting](BUILD_AND_RUN.md#troubleshooting) |
| "APK won't install" | Enable USB debugging, use `-r` flag | [BUILD_AND_RUN.md - Install on Device](BUILD_AND_RUN.md#using-command-line) |

See [INSTALLATION_GUIDE.md - Troubleshooting](INSTALLATION_GUIDE.md#troubleshooting) for detailed solutions.

---

## 📊 Time Estimates

| Phase | Time | Running Total |
|-------|------||
| Java Installation | 5-10 min | 5-10 min |
| Android Studio | 15-20 min | 20-30 min |
| SDK Components | 15-20 min | 35-50 min |
| Environment Setup | 3-5 min | 38-55 min |
| Verification | 5 min | 43-60 min |
| First Build* | 10-15 min | 53-75 min |
| Deploy to Device | 2-5 min | 55-80 min |

\* First build is slow. Subsequent builds: 2-3 minutes

---

## 🗂️ File Structure Overview

```
GenAiPro-Android/
│
├── 📚 Installation Guides
│   ├── INSTALLATION_CHECKLIST.md      ← Start here (checklist format)
│   ├── INSTALLATION_GUIDE.md          ← Detailed instructions
│   ├── VERIFY_INSTALLATION.bat        ← Run this to verify
│   └── SETUP_REQUIREMENTS.md          ← Overview of prerequisites
│
├── 📖 Build Guides
│   ├── BUILD_AND_RUN.md               ← Build & deployment guide
│   ├── QUICK_START.bat                ← Quick environment checker
│   └── setup-android-env.bat          ← Environment setup helper
│
├── 📋 Project Documentation
│   ├── README.md                      ← Project overview
│   ├── PROJECT_STATUS.md              ← Current status & architecture
│   ├── FILE_INVENTORY.md              ← All files created
│   └── INSTALLATION_AND_SETUP.md      ← This file
│
└── 🔧 Build System
    ├── build.gradle.kts               ← Root Gradle config
    ├── app/build.gradle.kts           ← App Gradle config
    ├── gradlew.bat                    ← Windows build wrapper
    └── settings.gradle.kts            ← Project settings
```

---

## ✅ Getting Started

### Step 1: Choose Your Path

- **Visual/Checklist person?** → [INSTALLATION_CHECKLIST.md](INSTALLATION_CHECKLIST.md)
- **Detail-oriented person?** → [INSTALLATION_GUIDE.md](INSTALLATION_GUIDE.md)
- **Just show me the commands?** → Below 👇

### Step 2: Install Everything

```powershell
# Phase 1: Java
# Download & run: jdk-17_windows-x64_bin.exe
# Verify: java -version

# Phase 2: Android Studio
# Download & run: android-studio-2024.1.1-windows.exe
# Wait for initial SDK setup

# Phase 3: SDK Components
# Launch Android Studio
# Settings → SDK Manager → Install:
#   - Android APIs 34, 33, 31
#   - NDK (r23+)
#   - CMake (3.22.1+)
#   - Build-Tools 34.0.0

# Phase 4: Environment Variables
# Windows Settings → Environment Variables
# Add:
#   JAVA_HOME = C:\Program Files\Java\jdk-17
#   ANDROID_HOME = C:\Users\YourName\AppData\Local\Android\Sdk
#   Add to PATH: Java/bin, SDK/platform-tools
```

### Step 3: Verify Installation

```powershell
cd C:\Users\david\Desktop\GenAiPro-Android
.\VERIFY_INSTALLATION.bat
```

### Step 4: Build the App

```powershell
.\gradlew.bat assembleDebug
# Wait 10-15 minutes for first build
# Output: app\build\outputs\apk\debug\app-debug.apk
```

### Step 5: Deploy & Test

```powershell
adb install app\build\outputs\apk\debug\app-debug.apk
adb shell am start -n com.genaipro.cyber_defense/.MainActivity
```

---

## 📞 Support

**Having issues?**

1. Check [INSTALLATION_GUIDE.md - Troubleshooting](INSTALLATION_GUIDE.md#troubleshooting)
2. Run [VERIFY_INSTALLATION.bat](VERIFY_INSTALLATION.bat) to diagnose
3. Review [BUILD_AND_RUN.md - Troubleshooting](BUILD_AND_RUN.md#troubleshooting)
4. Check [SETUP_REQUIREMENTS.md](SETUP_REQUIREMENTS.md)

---

## 🎯 Success Criteria

You're ready to build the app when:

- ✅ `java -version` returns Java 17.x
- ✅ `adb --version` returns ADB version info
- ✅ `$env:ANDROID_HOME` points to SDK directory
- ✅ Android SDK has APIs 31, 33, 34 installed
- ✅ NDK (r23+) is installed
- ✅ CMake (3.22+) is installed
- ✅ `.\VERIFY_INSTALLATION.bat` shows "ALL PREREQUISITES INSTALLED! ✓"

Once all above are true, you can build with:
```powershell
.\gradlew.bat assembleDebug
```

---

## 📚 Documentation Links

- **Java Downloads**: https://www.oracle.com/java/technologies/downloads/#java17
- **Android Studio**: https://developer.android.com/studio
- **Android SDK**: https://developer.android.com/studio/install
- **NDK Documentation**: https://developer.android.com/ndk
- **Gradle Guide**: https://gradle.org/learn-gradle/
- **JNI Tutorial**: https://docs.oracle.com/en/java/javase/17/docs/specs/jni/design.html

---

**Total Installation Time**: 45-75 minutes  
**Total Download Size**: ~3.5 GB  
**Disk Space Required**: ~8 GB  

**Ready?** Start with [INSTALLATION_CHECKLIST.md](INSTALLATION_CHECKLIST.md)! ✨
