@echo off
REM Android Development Environment Setup Script
REM Run this with Administrator privileges

echo ==================================================
echo Android Development Environment Setup
echo ==================================================
echo.

REM Check if running as admin
net session >nul 2>&1
if %errorLevel% neq 0 (
    echo ERROR: This script requires Administrator privileges
    echo Please right-click and select "Run as administrator"
    pause
    exit /b 1
)

REM Check Java installation
echo Checking Java installation...
java -version >nul 2>&1
if %errorLevel% equ 0 (
    echo √ Java is installed
    java -version
) else (
    echo ✗ Java is NOT installed
    echo.
    echo To install Java 17 JDK:
    echo 1. Visit: https://www.oracle.com/java/technologies/downloads/#java17
    echo 2. Download Windows x64 Installer
    echo 3. Run installer and follow prompts
    echo 4. Verify installation with: java -version
    echo.
)

echo.
echo ==================================================
echo Manual Installation Required
echo ==================================================
echo.
echo The following tools need to be installed manually:
echo.
echo 1. JAVA JDK 17 LTS
echo    Download: https://www.oracle.com/java/technologies/downloads/#java17
echo    Install to: C:\Program Files\Java\jdk-17
echo.
echo 2. ANDROID SDK
echo    Download: https://developer.android.com/studio
echo    Install Android Studio (includes SDK Manager)
echo.
echo 3. ANDROID NDK (r23 or later)
echo    Via Android Studio: Settings > SDK Manager > SDK Tools > NDK
echo.
echo 4. CMAKE (3.22.1+)
echo    Via Android Studio: Settings > SDK Manager > SDK Tools > CMake
echo.
echo After installation, set environment variables:
echo    JAVA_HOME = C:\Program Files\Java\jdk-17
echo    ANDROID_HOME = C:\Users\%USERNAME%\AppData\Local\Android\Sdk
echo.
echo Then run: gradlew.bat assembleDebug
echo.

pause
