#!/bin/bash
# Build ProjectBootstrap for Android: cross-compile C++ -> .so -> signed APK
#
# Usage: ./scripts/build-android.sh [x86_64|arm64-v8a]
#   Default: x86_64 (emulator). arm64-v8a for physical devices.
set -e

ABI="${1:-x86_64}"

case "$ABI" in
    x86_64)        LIB_DIR="x86_64"    ;;
    arm64-v8a)     LIB_DIR="arm64-v8a"  ;;
    *)
        echo "Usage: $0 [x86_64|arm64-v8a]"
        exit 1
        ;;
esac

VERSION=$(grep -oP 'project\(\w+ VERSION \K[0-9.]+' CMakeLists.txt)
[ -z "$VERSION" ] && VERSION="0.0.0"
SUFFIX=$(grep -oP 'set\(THEWORD_VERSION_SUFFIX "\K[^"]*' CMakeLists.txt)
FULL_VERSION="${VERSION}${SUFFIX}"

ANDROID_NDK="${ANDROID_NDK:-$HOME/Android/Sdk/ndk/25.2.9519653}"
ANDROID_SDK="${ANDROID_SDK:-$HOME/Android/Sdk}"
CMAKE_TOOLCHAIN="$ANDROID_NDK/build/cmake/android.toolchain.cmake"
BUILD_DIR="build-android-${ABI}"
APK_DIR="/tmp/apk-$$"
NDK_SYSROOT="$ANDROID_NDK/toolchains/llvm/prebuilt/linux-x86_64/sysroot"

if [ ! -f "$CMAKE_TOOLCHAIN" ]; then
    echo "Error: Android NDK toolchain not found at $CMAKE_TOOLCHAIN"
    echo "Set ANDROID_NDK environment variable or install NDK 25.2.9519653"
    exit 1
fi

echo "=== Configuring for ${ABI} with NDK: $ANDROID_NDK ==="
cmake -B "$BUILD_DIR" \
    -DCMAKE_TOOLCHAIN_FILE="$CMAKE_TOOLCHAIN" \
    -DANDROID_ABI="${ABI}" \
    -DANDROID_PLATFORM=android-24 \
    -DCMAKE_BUILD_TYPE=Release \
    -DPLATFORM=Android \
    -DANDROID_NDK="$ANDROID_NDK" \
    -DOPENGL_INCLUDE_DIR="$NDK_SYSROOT/usr/include" \
    -G "Ninja" > /tmp/cmake-android.log 2>&1 && echo "Config OK" || { echo "Config FAILED"; tail -30 /tmp/cmake-android.log; exit 1; }

echo "=== Building ==="
cmake --build "$BUILD_DIR" --parallel 2>&1 | grep -vE "^\[[0-9]+/[0-9]+\] Building"

echo "=== Compiling Java Activity ==="
BUILD_TOOLS="$ANDROID_SDK/build-tools/34.0.0"
PLATFORM_JAR="$ANDROID_SDK/platforms/android-24/android.jar"
JAVA_SRC="src/main/java/com/projectbootstrap/app/MainActivity.java"
JAVA_OBJ="/tmp/java-obj-$$"
mkdir -p "$JAVA_OBJ"
if [ -f "$JAVA_SRC" ] && command -v javac &>/dev/null; then
    javac -cp "$PLATFORM_JAR" -d "$JAVA_OBJ" "$JAVA_SRC"
    D8="$BUILD_TOOLS/d8"
    DX="$BUILD_TOOLS/dx"
    if [ -x "$D8" ]; then
        "$D8" --lib "$PLATFORM_JAR" --output "$JAVA_OBJ" "$JAVA_OBJ/com/projectbootstrap/app/MainActivity.class"
    elif [ -x "$DX" ]; then
        "$DX" --dex --output="$JAVA_OBJ/classes.dex" "$JAVA_OBJ"
    else
        echo "Warning: Neither d8 nor dx found. Skipping Java compilation."
        rm -rf "$JAVA_OBJ"
        JAVA_OBJ=""
    fi
else
    echo "Warning: Java source or javac not found. Using NativeActivity only."
    rm -rf "$JAVA_OBJ"
    JAVA_OBJ=""
fi

echo "=== Packaging APK ==="
$BUILD_TOOLS/aapt package -f -M AndroidManifest.xml \
    -I "$PLATFORM_JAR" \
    -F /tmp/game-base-$$.apk

cp /tmp/game-base-$$.apk /tmp/game-unsigned-$$.apk

mkdir -p "$APK_DIR/lib/${LIB_DIR}"
cp "$BUILD_DIR/libgame.so" "$APK_DIR/lib/${LIB_DIR}/"
if [ -n "$JAVA_OBJ" ] && [ -f "$JAVA_OBJ/classes.dex" ]; then
    cp "$JAVA_OBJ/classes.dex" "$APK_DIR/"
fi

CACERT_DIR="assets/certs"
CACERT_FILE="$CACERT_DIR/cacert.pem"
if [ ! -f "$CACERT_FILE" ]; then
    mkdir -p "$CACERT_DIR"
    curl -sL --connect-timeout 10 \
        "https://curl.se/ca/cacert.pem" -o "$CACERT_FILE" \
        && echo "Downloaded CA cert bundle" \
        || echo "Warning: could not download CA cert bundle"
fi

cp -rL assets "$APK_DIR/"
[ -f .env ] && cp .env "$APK_DIR/assets/"
(cd "$APK_DIR" && zip -qr /tmp/game-unsigned-$$.apk lib/ classes.dex assets/)

$BUILD_TOOLS/zipalign -f 4 /tmp/game-unsigned-$$.apk /tmp/game-aligned-$$.apk 2>/dev/null

mkdir -p dist

KEYSTORE="${KEYSTORE:-$HOME/.android/debug.keystore}"
if [ ! -f "$KEYSTORE" ]; then
    mkdir -p "$HOME/.android"
    keytool -genkey -v -keystore "$KEYSTORE" -alias androiddebugkey \
        -keyalg RSA -keysize 2048 -validity 10000 \
        -storepass android -keypass android \
        -dname "CN=, OU=, O=, L=, S=, C="
fi

$BUILD_TOOLS/apksigner sign --ks "$KEYSTORE" \
    --ks-pass pass:android --key-pass pass:android \
    --min-sdk-version 24 \
    --out "dist/game-${ABI}-v${FULL_VERSION}.apk" /tmp/game-aligned-$$.apk

rm -rf "$APK_DIR" /tmp/game-*-$$.apk

echo "=== APK ready: dist/game-${ABI}-v${FULL_VERSION}.apk ($(stat -c%s "dist/game-${ABI}-v${FULL_VERSION}.apk") bytes) ==="
