#!/bin/sh
set -eu

build_dir="${TARGET_TEMP_DIR}/redshift-formula"
architectures=$(printf '%s' "$ARCHS" | tr ' ' ';')
cmake -S "$SRCROOT" -B "$build_dir" -G "Unix Makefiles" \
    "-DCMAKE_BUILD_TYPE=$CONFIGURATION" \
    "-DCMAKE_OSX_ARCHITECTURES=$architectures" \
    "-DCMAKE_OSX_SYSROOT=$SDKROOT" \
    "-DCMAKE_OSX_DEPLOYMENT_TARGET=${MACOSX_DEPLOYMENT_TARGET:-}"
cmake --build "$build_dir" --target redshift_build
cmake --install "$build_dir" --prefix "$build_dir/install"
mkdir -p "$TARGET_BUILD_DIR"
cmake -E copy_if_different "$build_dir/install/binary/libredshift.dylib" \
    "$TARGET_BUILD_DIR/$EXECUTABLE_PATH"

if [ -n "${WorkspaceDir:-}" ] && [ -f "$WorkspaceDir/../operating_system/tool/bin/_on_after_build_dylib" ]; then
    . "$WorkspaceDir/../operating_system/tool/bin/_on_after_build_dylib"
fi
