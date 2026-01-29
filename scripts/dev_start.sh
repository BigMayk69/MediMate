#!/bin/bash

# MediMate Development Startup Script

echo "========================================="
echo "  MediMate Development Environment"
echo "========================================="
echo ""

# Function to check if a port is in use
check_port() {
    if lsof -Pi :$1 -sTCP:LISTEN -t >/dev/null 2>&1; then
        return 0
    else
        return 1
    fi
}

# Start MediCore C++ Engine
echo "1. Starting MediCore Engine (C++)..."
if check_port 8080; then
    echo "   ⚠️  Port 8080 already in use"
else
    cd medicore
    ./scripts/run_medicore.sh &
    MEDICORE_PID=$!
    echo "   ✓ MediCore started (PID: $MEDICORE_PID)"
    cd ..
fi

sleep 3

# Start Backend
echo ""
echo "2. Starting Backend (Java)..."
if check_port 8081; then
    echo "   ⚠️  Port 8081 already in use"
else
    cd backend
    mvn spring-boot:run &
    BACKEND_PID=$!
    echo "   ✓ Backend started (PID: $BACKEND_PID)"
    cd ..
fi

sleep 5

# Start Frontend (simple HTTP server)
echo ""
echo "3. Starting Frontend..."
if check_port 3000; then
    echo "   ⚠️  Port 3000 already in use"
else
    cd frontend
    python3 -m http.server 3000 &
    FRONTEND_PID=$!
    echo "   ✓ Frontend started (PID: $FRONTEND_PID)"
    cd ..
fi

echo ""
echo "========================================="
echo "  All services started!"
echo "========================================="
echo ""
echo "  MediCore:  http://localhost:8080"
echo "  Backend:   http://localhost:8081"
echo "  Frontend:  http://localhost:3000"
echo ""
echo "Press Ctrl+C to stop all services"

# Wait for interrupt
trap "kill $MEDICORE_PID $BACKEND_PID $FRONTEND_PID 2>/dev/null; exit" INT
wait
