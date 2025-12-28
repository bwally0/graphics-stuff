#!/usr/bin/env bash
set -e

# usage: ./run.sh [-b] [build_type]
# -b : clean build
# build_type: Debug or Release (default: Release)

FLAG=$1
if [ "$FLAG" == "-b" ]; then
    BUILD_TYPE=${2:-Release}
else
    BUILD_TYPE=${1:-Release}
fi

BUILD_DIR=build/$BUILD_TYPE
TOOLCHAIN_FILE=$BUILD_DIR/generators/conan_toolchain.cmake
EXECUTABLE_NAME=graphics_stuff

if [ "$FLAG" == "-b" ]; then
    conan install . --build=missing
    cmake -S . -B $BUILD_DIR -DCMAKE_BUILD_TYPE=$BUILD_TYPE -DCMAKE_TOOLCHAIN_FILE=$TOOLCHAIN_FILE
fi

cmake --build $BUILD_DIR
./$BUILD_DIR/$EXECUTABLE_NAME