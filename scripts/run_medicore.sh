#!/bin/bash

# MediCore C++ Engine Runner Script

echo "Starting MediCore Engine..."

# Build if needed
if [ ! -d "medicore/build" ]; then
    echo "Building MediCore..."
    cd medicore
    mkdir -p build
    cd build
    cmake ..
    make
    cd ../..
fi

# Run the server
echo "Launching MediCore server on port 8080..."
./medicore/build/medicore_server

echo "MediCore Engine stopped."
