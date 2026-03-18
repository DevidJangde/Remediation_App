# Retrofit
-keep class retrofit2.** { *; }
-keepattributes Signature
-keepattributes *Annotation*

# OkHttp
-keep class okhttp3.** { *; }

# GSON
-keep class com.google.gson.** { *; }
-keepclassmembers class ** {
    @com.google.gson.annotations.SerializedName <fields>;
}

# Kotlin
-keepnames class kotlinx.** { *; }

# Java WebSocket
-keep class org.java_websocket.** { *; }

# Native JNI
-keepclasseswithmembernames class * {
    native <methods>;
}

# Timber logging
-keep class timber.log.** { *; }

# Room
-keep class * extends androidx.room.RoomDatabase
-keep @androidx.room.Entity class *
-keepclassmembers class * {
    @androidx.room.PrimaryKey <fields>;
    @androidx.room.ColumnInfo <fields>;
}

# App models
-keep class com.genaipro.cyber_defense.data.model.** { *; }
-keep class com.genaipro.cyber_defense.native.** { *; }

# Debugging
-keepattributes SourceFile,LineNumberTable
-renamesourcefileattribute SourceFile
