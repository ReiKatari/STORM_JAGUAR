-keepattributes SourceFile,LineNumberTable
-keepattributes *Annotation*,Signature,InnerClasses,EnclosingMethod
-keepclassmembers enum * { *; }

# Keep JNI bridge and native DTOs intact
-keep class ru.stormgames.jaguar.NativeCore { *; }
-keep class ru.stormgames.jaguar.RomInfo { *; }
-keep class ru.stormgames.jaguar.** { *; }

# Keep app models, preferences, RetroAchievements, and Dual-Mirror Updater DTOs
-keep class com.stormjaguar.emulator.model.** { *; }
-keep class com.stormjaguar.emulator.data.** { *; }
-keep class com.stormjaguar.emulator.update.** { *; }
-keep class com.stormjaguar.emulator.vulkandriver.** { *; }
-keep class com.stormjaguar.emulator.sgw.** { *; }

# Keep Parcelables & standard JSON/Coil integrations
-keepclassmembers class * implements android.os.Parcelable {
    public static final ** CREATOR;
}
-keep class org.json.** { *; }
-keep class coil.** { *; }
-keep class * implements coil.fetch.Fetcher { *; }
-keep class * implements coil.fetch.Fetcher$Factory { *; }
