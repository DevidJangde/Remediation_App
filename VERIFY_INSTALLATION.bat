@echo off
REM Comprehensive Installation Verification Script
REM This script checks if all prerequisites are correctly installed

setlocal enabledelayedexpansion

cls
echo.
echo ========================================
echo Java ^& Android SDK Installation Verifier
echo ========================================
echo.

set allGood=1

REM Check Java
echo [1/7] Checking Java JDK 17...
java -version >nul 2>&1
if %errorLevel% equ 0 (
    echo √ Java is installed
    for /f "tokens=*" %%a in ('java -version 2^>^&1') do (
        echo   %%a
        goto :javaFound
    )
    :javaFound
) else (
    echo ! Java NOT found
    echo   Run: https://www.oracle.com/java/technologies/downloads/#java17
    set allGood=0
)
echo.

REM Check JAVA_HOME
echo [2/7] Checking JAVA_HOME environment variable...
if defined JAVA_HOME (
    echo √ JAVA_HOME is set to: %JAVA_HOME%
    if exist "%JAVA_HOME%\bin\java.exe" (
        echo √ Java executable found
    ) else (
        echo ! Java executable NOT found
        set allGood=0
    )
) else (
    echo ! JAVA_HOME is NOT set
    echo   Set to: C:\Program Files\Java\jdk-17
    set allGood=0
)
echo.

REM Check Android SDK
echo [3/7] Checking Android SDK...
if defined ANDROID_HOME (
    echo √ ANDROID_HOME is set to: %ANDROID_HOME%
    
    REM Check for platforms
    if exist "%ANDROID_HOME%\platforms" (
        echo √ SDK platforms folder found
        dir "%ANDROID_HOME%\platforms" /b | findstr /r "^android-" >nul
        if %errorLevel% equ 0 (
            echo √ Android API platforms installed:
            for /d %%d in ("%ANDROID_HOME%\platforms\android-*") do (
                echo   - %%~nxd
            )
        ) else (
            echo ! No Android API platforms found
            set allGood=0
        )
    ) else (
        echo ! SDK platforms folder NOT found
        set allGood=0
    )
) else (
    echo ! ANDROID_HOME is NOT set
    echo   Set to: C:\Users\YourName\AppData\Local\Android\Sdk
    set allGood=0
)
echo.

REM Check NDK
echo [4/7] Checking Android NDK...
if defined ANDROID_HOME (
    if exist "%ANDROID_HOME%\ndk" (
        echo √ NDK folder found
        for /d %%d in ("%ANDROID_HOME%\ndk\*") do (
            echo √ NDK version: %%~nxd
            goto :ndkFound
        )
        :ndkFound
    ) else (
        echo ! NDK NOT installed
        echo   Install via Android Studio: Settings ^> SDK Manager ^> NDK (Side by Side)
        set allGood=0
    )
)
echo.

REM Check CMake
echo [5/7] Checking CMake...
if defined ANDROID_HOME (
    if exist "%ANDROID_HOME%\cmake" (
        echo √ CMake folder found
        for /d %%d in ("%ANDROID_HOME%\cmake\*") do (
            echo √ CMake version: %%~nxd
            goto :cmakeFound
        )
        :cmakeFound
    ) else (
        echo ! CMake NOT installed
        echo   Install via Android Studio: Settings ^> SDK Manager ^> CMake
        set allGood=0
    )
)
echo.

REM Check ADB
echo [6/7] Checking ADB (Android Debug Bridge)...
adb --version >nul 2>&1
if %errorLevel% equ 0 (
    echo √ ADB is available
    for /f "tokens=*" %%a in ('adb --version 2^>^&1') do (
        echo   %%a
        goto :adbFound
    )
    :adbFound
) else (
    echo ! ADB NOT found
    echo   Make sure platform-tools is installed
    set allGood=0
)
echo.

REM Check local.properties
echo [7/7] Checking local.properties...
if exist "local.properties" (
    echo √ local.properties exists
    for /f "delims=" %%a in (local.properties) do (
        echo   %%a
    )
) else (
    echo ! local.properties NOT found
    echo   It will be auto-created during build
)
echo.

echo ========================================
if %allGood% equ 1 (
    echo Status: ALL PREREQUISITES INSTALLED! ✓
    echo.
    echo You can now build the app:
    echo   .\gradlew.bat assembleDebug
    echo.
) else (
    echo Status: INSTALLATION INCOMPLETE
    echo.
    echo Please follow the installation guide:
    echo   INSTALLATION_GUIDE.md
    echo.
)
echo ========================================
echo.

pause
