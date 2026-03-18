@if "%DEBUG%" == "" @echo off
@rem
@rem Copyright 2015 the original author or authors.
@rem
@rem Licensed under the Apache License, Version 2.0 (the "License");
@rem you may not use this file except in compliance with the License.
@rem You may obtain a copy of the License at
@rem
@rem      https://www.apache.org/licenses/LICENSE-2.0
@rem
@rem Unless required by applicable law or agreed to in writing, software
@rem distributed under the License is distributed on an "AS IS" BASIS,
@rem WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
@rem See the License for the specific language governing permissions and
@rem limitations under the License.
@rem

@echo off
setlocal

set DIRNAME=%~dp0
if "%DIRNAME%" == "" set DIRNAME=.

REM Check if Java is available
java -version >nul 2>&1
if %errorLevel% neq 0 (
    echo.
    echo ERROR: Java not found in PATH
    echo.
    echo Please install Java JDK 17 or later:
    echo https://www.oracle.com/java/technologies/downloads/#java17
    echo.
    echo Or set JAVA_HOME environment variable to your JDK installation.
    echo.
    exit /b 1
)

REM Check for JAVA_HOME
if not exist "%JAVA_HOME%" (
    for /f "tokens=*" %%i in ('where java') do set JAVA_EXE=%%i
    for %%I in ("%JAVA_EXE%") do set JAVA_HOME=%%~dpI..
)

set GRADLE_JAR=%DIRNAME%gradle\wrapper\gradle-wrapper.jar

REM Download gradle wrapper if missing
if not exist "%GRADLE_JAR%" (
    echo Downloading Gradle wrapper...
    
    if not exist "%DIRNAME%gradle" mkdir "%DIRNAME%gradle"
    if not exist "%DIRNAME%gradle\wrapper" mkdir "%DIRNAME%gradle\wrapper"
    
    powershell -NoProfile -ExecutionPolicy Bypass -Command ^
        "$ProgressPreference = 'SilentlyContinue'; Invoke-WebRequest -Uri 'https://services.gradle.org/distributions/gradle-8.2-bin.zip' -OutFile '%DIRNAME%gradle-8.2-bin.zip'; ^
        Expand-Archive -Path '%DIRNAME%gradle-8.2-bin.zip' -DestinationPath '%DIRNAME%'; ^
        Move-Item -Path '%DIRNAME%gradle-8.2\gradlew.bat' -Destination '%DIRNAME%gradlew-temp.bat' -Force; ^
        Remove-Item -Path '%DIRNAME%gradle-8.2' -Recurse -Force; ^
        Remove-Item -Path '%DIRNAME%gradle-8.2-bin.zip' -Force"
    
    if %errorLevel% neq 0 (
        echo.
        echo ERROR: Failed to download Gradle
        echo.
        echo Please install Gradle manually or download gradle-8.2 from:
        echo https://gradle.org/releases/
        echo.
        exit /b 1
    )
)

@rem Get command-line arguments, handling Windows variants
if not "%OS%" == "Windows_NT" goto win9xME_args

@rem Slurp the command line arguments.
set CMD_LINE_ARGS=
set _SKIP=2

:win9xME_args_slurp
if "x%~1" == "x" goto execute

set CMD_LINE_ARGS=%*

:execute
setlocal enabledelayedexpansion

REM Execute gradle using Java
"%JAVA_HOME%\bin\java.exe" ^
  -classpath "%GRADLE_JAR%" ^
  org.gradle.wrapper.GradleWrapperMain ^
  %CMD_LINE_ARGS%

endlocal
exit /b %ERRORLEVEL%
