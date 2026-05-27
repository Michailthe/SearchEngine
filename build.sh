#!/bin/bash

echo "========================================"
echo "Building SearchEngine Project"
echo "========================================"
echo ""

# Create build directory if it doesn't exist
if [ ! -d "build" ]; then
    echo "Creating build directory..."
    mkdir build
fi

# Navigate to build directory
cd build

echo "Running CMake configuration..."
cmake ..

if [ $? -ne 0 ]; then
    echo "CMake configuration failed!"
    cd ..
    exit 1
fi

echo ""
echo "Building project..."
cmake --build . --config Release

if [ $? -ne 0 ]; then
    echo "Build failed!"
    cd ..
    exit 1
fi

echo ""
echo "========================================"
echo "Build completed successfully!"
echo "========================================"
echo ""
echo "Executable location: build/bin/search_engine"
echo ""
echo "To run the program:"
echo "  cd build/bin"
echo "  ./search_engine"
echo ""

cd ..

# Make the executable runnable
chmod +x build/bin/search_engine 2>/dev/null

exit 0
