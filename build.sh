#!/bin/bash

# Qt5 Build Script - Compile Qt5 programs without CMake
# Usage: ./build.sh filename.cpp
# Example: ./build.sh graphicsCorrect.cpp

if [ $# -eq 0 ]; then
    echo "Usage: $0 <source_file.cpp>"
    echo "Example: $0 graphics.cpp"
    exit 1
fi

SOURCE_FILE="$1"
OUTPUT_FILE="${1%.cpp}"

# Check if Qt5 is installed
if ! pkg-config --exists Qt5Core Qt5Widgets Qt5Gui; then
    echo "Error: Qt5 not found on this system!"
    echo "Install with: sudo apt install qt5-default qtbase5-dev"
    exit 1
fi

# Check if source file exists
if [ ! -f "$SOURCE_FILE" ]; then
    echo "Error: File '$SOURCE_FILE' not found!"
    exit 1
fi

echo "Building $SOURCE_FILE..."

# Check if file contains Q_OBJECT macro
if grep -q "Q_OBJECT" "$SOURCE_FILE"; then
    echo "Q_OBJECT detected, running MOC..."
    MOC_FILE="${SOURCE_FILE%.cpp}_moc.cpp"

    # Generate MOC file
    /usr/lib/qt5/bin/moc "$SOURCE_FILE" -o "$MOC_FILE"

    # Compile with MOC file
    g++ -fPIC -std=c++17 \
        `pkg-config --cflags Qt5Core Qt5Widgets Qt5Gui` \
        "$SOURCE_FILE" "$MOC_FILE" \
        `pkg-config --libs Qt5Core Qt5Widgets Qt5Gui` \
        -o "$OUTPUT_FILE"

    # Clean up MOC file (optional - comment out if you want to keep it)
    rm -f "$MOC_FILE"
else
    # Compile without MOC
    g++ -fPIC -std=c++17 \
        `pkg-config --cflags Qt5Core Qt5Widgets Qt5Gui` \
        "$SOURCE_FILE" \
        `pkg-config --libs Qt5Core Qt5Widgets Qt5Gui` \
        -o "$OUTPUT_FILE"
fi

# Check if compilation was successful
if [ $? -eq 0 ]; then
    echo "✓ Build successful! Executable: $OUTPUT_FILE"
    echo "Run with: ./$OUTPUT_FILE"
else
    echo "✗ Build failed!"
    exit 1
fi