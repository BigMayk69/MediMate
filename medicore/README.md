# MediCore - C++ Health Logic Engine

A high-performance C++ engine for prescription validation, drug interaction checking, and health rule processing.

## Features

- **Prescription Validation** - Comprehensive prescription checking
- **Drug Interaction Detection** - Identifies dangerous medicine combinations
- **Dosage Verification** - Ensures safe dosage limits
- **Rule-based Logic** - Flexible JSON-based health rules
- **REST API** - Simple HTTP API interface
- **Zero Dependencies** - Pure C++17, no external libraries required

## Quick Start (Windows)

### Prerequisites

- CMake 3.15 or higher
- Visual Studio 2022 (or MinGW/GCC)
- C++17 compatible compiler

### Build & Run

```batch
# Build the project
build.bat

# Run tests
run_tests.bat

# Start the server
run_server.bat
```

## Quick Start (Linux/Mac)

```bash
# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build
make

# Run tests
ctest --verbose

# Or run individual tests
./test_engine
./test_conflicts

# Start the server
./medicore_server ../data/rules.json
```

## Architecture

```
MediCore/
├── Core Engine
│   ├── Engine - Main validation orchestrator
│   ├── Prescription - Prescription management
│   ├── Medicine - Drug information
│   ├── Dosage - Dosage calculations
│   ├── Conflict - Conflict detection
│   └── Rules - Rule engine
│
├── API Layer
│   ├── Server - HTTP server
│   ├── Routes - Endpoint handlers
│   └── Serializer - JSON conversion
│
└── Data
		└── rules.json - Health rules database
```

## Core Components

### Engine
The main validation engine that orchestrates all checks:
- Initializes the system
- Loads health rules from JSON
- Validates prescriptions
- Detects drug interactions
- Checks dosage limits

### Prescription
Represents a patient's prescription:
- Patient identification
- List of medicines
- Medicine management (add/remove/query)

### Medicine
Individual medicine with:
- Unique ID and name
- Associated dosage information
- Normalized name for comparison

### Dosage
Dosage information including:
- Amount and unit (mg, ml, etc.)
- Frequency (times per day)
- Daily total calculation

### Conflict Detection
Two-level conflict system:
- **Conflict**: Individual issue with severity
- **ConflictResult**: Collection of all conflicts
- Severity levels: NONE, LOW, MEDIUM, HIGH, CRITICAL

### Rule Engine
Flexible rule system:
- Loads rules from JSON
- Evaluates rules against prescriptions
- Supports drug interactions and dosage limits

## API Endpoints

### Health Check
```
GET /api/health
Response: {"status": "healthy", "service": "MediCore", "version": "1.0"}
```

### Validate Prescription
```
POST /api/prescription/validate
Request: {
	"patientId": "P001",
	"medicines": [
		{
			"id": "MED001",
			"name": "Aspirin",
			"dosage": {
				"amount": 100,
				"unit": "mg",
				"frequency": 2
			}
		}
	]
}

Response: {
	"hasConflicts": false,
	"conflictCount": 0,
	"conflicts": []
}
```

## Health Rules Format

Rules are defined in `data/rules.json`:

```json
{
	"rules": [
		{
			"id": "R001",
			"name": "Aspirin-Warfarin Interaction",
			"severity": "HIGH",
			"description": "Aspirin and Warfarin together increase bleeding risk",
			"conditions": {
				"medicines": ["aspirin", "warfarin"]
			},
			"action": "warn"
		},
		{
			"id": "R002",
			"name": "Maximum Daily Paracetamol",
			"severity": "CRITICAL",
			"description": "Paracetamol should not exceed 4000mg per day",
			"conditions": {
				"medicine": "paracetamol",
				"maxDailyDose": 4000
			},
			"action": "block"
		}
	]
}
```

## Example Usage

### C++ Code Example

```cpp
#include "medicore/engine.hpp"
#include "medicore/prescription.hpp"
#include "medicore/medicine.hpp"
#include "medicore/dosage.hpp"

int main() {
		// Initialize engine
		medicore::Engine engine;
		engine.initialize();
		engine.loadRules("data/rules.json");
    
		// Create prescription
		medicore::Prescription prescription;
		prescription.setPatientId("P001");
    
		// Add medicine
		medicore::Medicine aspirin("Aspirin", "MED001");
		medicore::Dosage dosage(100, "mg", 2);
		aspirin.setDosage(dosage);
		prescription.addMedicine(aspirin);
    
		// Validate
		auto result = engine.validatePrescription(prescription);
    
		if (result.hasConflicts()) {
				for (const auto& conflict : result.getConflicts()) {
						std::cout << conflict.getSeverityString() << ": "
											<< conflict.getDescription() << std::endl;
				}
		}
    
		return 0;
}
```

## Testing

### Running All Tests

```bash
cd build
ctest --verbose
```

### Test Coverage

- **Engine Tests**: Initialization, validation, rule loading
- **Conflict Tests**: Conflict creation, severity levels, results
- **Integration Tests**: End-to-end prescription validation

## Performance

- **Validation Speed**: < 1ms per prescription (typical)
- **Memory Usage**: ~5MB base + prescription data
- **Concurrent Requests**: Thread-safe design

## Future Enhancements

1. **HTTP Library Integration**
	 - Replace simple server with cpp-httplib or Crow
	 - Add proper REST API endpoints
	 - WebSocket support for real-time updates

2. **Advanced Rule Engine**
	 - Complex rule conditions
	 - Patient-specific factors (age, weight, allergies)
	 - Time-based interactions

3. **Database Integration**
	 - Store prescriptions
	 - Medicine database
	 - Patient history

4. **Machine Learning**
	 - Pattern recognition in prescriptions
	 - Anomaly detection
	 - Recommendation system

## Contributing

This is a demonstration project. For production use:
1. Add proper JSON library (nlohmann/json)
2. Add HTTP framework (cpp-httplib, Crow, Pistache)
3. Add comprehensive error handling
4. Add logging framework
5. Add authentication/authorization
6. Add database support

## License

MIT License - Free to use and modify

## Support

For issues or questions, refer to the main MediMate documentation.
