#!/usr/bin/env bash

# Gradle wrapper script for macOS/Linux

# Check Java
if ! command -v java &> /dev/null; then
    echo "ERROR: Java not found. Please install JDK 17 or later"
    echo "Download: https://www.oracle.com/java/technologies/downloads/#java17"
    exit 1
fi

echo "Java version:"
java -version

# Check Android SDK
if [ -z "$ANDROID_HOME" ]; then
    if [ -d ~/Library/Android/sdk ]; then
        export ANDROID_HOME=~/Library/Android/sdk
    elif [ -d ~/Android/Sdk ]; then
        export ANDROID_HOME=~/Android/Sdk
    else
        echo "ERROR: ANDROID_HOME not set and SDK not found"
        echo "Please install Android SDK and set ANDROID_HOME environment variable"
        exit 1
    fi
fi

echo "ANDROID_HOME: $ANDROID_HOME"

# Run Gradle build
./gradlew "$@"
