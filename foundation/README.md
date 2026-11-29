# Choco Foundation

A platform-neutral C++20 foundation for Choco's Android loader ecosystem.

## Included
- API version and core version info
- Log sink (Android Logcat or stderr)
- Mod metadata registry with ID validation, duplicate detection and API checks
- Typed event bus and unsubscribe tokens
- Native unit tests, independent of the Geometry Dash process

## Desktop build and test
    cmake -S foundation -B build/foundation -DCHOCO_BUILD_TESTS=ON
    cmake --build build/foundation
    ctest --test-dir build/foundation --output-on-failure

## Android ARM64 build
    cmake -S foundation -B build/android-arm64 -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK/build/cmake/android.toolchain.cmake" -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-26 -DCHOCO_BUILD_TESTS=OFF
    cmake --build build/android-arm64

This milestone provides SDK primitives and metadata registration. It does not yet execute packaged native mods or implement game-specific memory hooks. The package format remains unfinalized.
