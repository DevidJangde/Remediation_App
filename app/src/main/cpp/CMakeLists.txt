cmake_minimum_required(VERSION 3.22.1)
project(cyber_defense_native)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable optimization for Release builds
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# Add native library
add_library(cyber_defense_jni SHARED
    src/main/cpp/jni_bridge.cpp
    src/main/cpp/threat_engine.cpp
    src/main/cpp/bayesian_inference.cpp
    src/main/cpp/attack_path_analyzer.cpp
    src/main/cpp/graph_operations.cpp
)

# Link Android log library
find_library(log-lib log)
target_link_libraries(cyber_defense_jni ${log-lib})

# JNI headers
find_package(JNI REQUIRED)
if(JNI_FOUND)
    message("JNI found: ${JAVA_INCLUDE_PATH}")
    target_include_directories(cyber_defense_jni PRIVATE ${JAVA_INCLUDE_PATH})
else()
    message(FATAL_ERROR "JNI not found")
endif()

# Export symbols for JNI
set_property(TARGET cyber_defense_jni APPEND PROPERTY
    COMPILE_FLAGS "-fvisibility=hidden"
)
