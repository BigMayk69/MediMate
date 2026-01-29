# MediMate Backend

Java/Spring Boot backend service for the MediMate health management system.

## Features

- REST API for prescription management
- Integration with MediCore C++ engine
- Database persistence
- User authentication
- API documentation

## Prerequisites

- Java 17 or higher
- Maven 3.8+
- MediCore server running

## Building

```bash
mvn clean install
```

## Running

```bash
mvn spring-boot:run
```

The server will start on `http://localhost:8081`

## Configuration

Edit `resources/application.yml` to configure:
- Database connection
- MediCore engine endpoint
- Server port
- Logging
