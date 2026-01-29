#!/bin/bash

# Database Seeding Script

echo "Seeding MediMate database..."

# Check if backend is running
if ! curl -s http://localhost:8081/actuator/health > /dev/null; then
    echo "Error: Backend server is not running on port 8081"
    exit 1
fi

# Seed medicines
echo "Seeding medicines..."
curl -X POST http://localhost:8081/api/medicine \
  -H "Content-Type: application/json" \
  -d '{
    "id": "MED001",
    "name": "Aspirin",
    "description": "Pain reliever and anti-inflammatory"
  }'

curl -X POST http://localhost:8081/api/medicine \
  -H "Content-Type: application/json" \
  -d '{
    "id": "MED002",
    "name": "Warfarin",
    "description": "Blood thinner"
  }'

curl -X POST http://localhost:8081/api/medicine \
  -H "Content-Type: application/json" \
  -d '{
    "id": "MED003",
    "name": "Paracetamol",
    "description": "Pain and fever reducer"
  }'

echo ""
echo "Database seeding completed!"
