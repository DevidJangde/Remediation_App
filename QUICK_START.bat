@echo off
REM Quick Start Script for Cyber Defense AI Android App
REM This script checks prerequisites and provides setup instructions

echo.
echo ========================================
echo Cyber Defense AI - Android App
echo Quick Start
echo ========================================
echo.

REM Check Java
echo [1/5] Checking Java installation...
java -version >nul 2>&1
if %errorLevel% equ 0 (
    echo √ Java is installed
    java -version
) else (
    echo ✗ Java is NOT installed
    echo.
    echo ACTION REQUIRED: Install Java JDK 17
    echo Download: https://www.oracle.com/java/technologies/downloads/#java17
    echo.
)

REM Check Android SDK
echo.
echo [2/5] Checking Android SDK...
if exist "%ANDROID_HOME%\platforms\android-34" (
    echo √ Android SDK 34 is installed
) else (
    echo ✗ Android SDK not properly configured
    echo ACTION REQUIRED: Install Android Studio and configure SDK
    echo.
)

REM Check NDK
echo [3/5] Checking Android NDK...
if exist "%ANDROID_HOME%\ndk" (
    echo √ Android NDK is installed
) else (
    echo ✗ Android NDK not found
    echo ACTION REQUIRED: Install NDK via Android Studio SDK Manager
)

REM Check CMake
echo.
echo [4/5] Checking CMake...
if exist "%ANDROID_HOME%\cmake" (
    echo √ CMake is installed
) else (
    echo ✗ CMake not found
    echo ACTION REQUIRED: Install CMake via Android Studio SDK Manager
)

REM Check local.properties
echo.
echo [5/5] Checking build configuration...
if exist "local.properties" (
    echo √ local.properties exists
) else (
    echo ✗ local.properties not found
    echo Creating local.properties...
    (
        echo sdk.dir=%ANDROID_HOME%
        echo ndk.dir=%ANDROID_HOME%\ndk\23.1.7779620
        echo cmake.dir=%ANDROID_HOME%\cmake\3.22.1
    ) > local.properties
    echo √ local.properties created
)

echo.
echo ========================================
echo SETUP COMPLETE
echo ========================================
echo.
echo Next steps:
echo.
echo 1. Verify all prerequisites are installed
echo    See: BUILD_AND_RUN.md
echo.
echo 2. Run build command:
echo    .\gradlew.bat assembleDebug
echo.
echo 3. Deploy to device/emulator:
echo    adb install app\build\outputs\apk\debug\app-debug.apk
echo.
echo 4. Start app:
echo    adb shell am start -n com.genaipro.cyber_defense/.MainActivity
echo.
echo For detailed instructions, see: BUILD_AND_RUN.md
echo.

pause
