#!/bin/bash

echo "========================================"
echo "Compiling SearchEngine (Quick Build)"
echo "========================================"
echo ""

# Create output directories
mkdir -p bin/config
mkdir -p bin/resources

echo "Compiling source files..."
g++ -std=c++17 -Wall -Wextra -Iinclude \
    src/InvertedIndex.cpp \
    src/SearchServer.cpp \
    src/ConverterJSON.cpp \
    src/main.cpp \
    -o bin/search_engine

if [ $? -ne 0 ]; then
    echo ""
    echo "========================================"
    echo "Compilation FAILED!"
    echo "========================================"
    echo ""
    echo "Please check the error messages above."
    exit 1
fi

echo ""
echo "Copying configuration files..."
cp -f config/*.json bin/config/ 2>/dev/null || true
cp -f resources/*.txt bin/resources/ 2>/dev/null || true

echo ""
echo "Making executable..."
chmod +x bin/search_engine

echo ""
echo "========================================"
echo "Compilation SUCCESSFUL!"
echo "========================================"
echo ""
echo "Executable: bin/search_engine"
echo ""
echo "To run the program:"
echo "  cd bin"
echo "  ./search_engine"
echo ""

exit 0
