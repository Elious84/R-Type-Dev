.PHONY: help docker-build docker-build-server docker-build-client docker-up docker-down docker-logs docker-clean

help:
	@echo "R-Type Docker Commands"
	@echo "======================"
	@echo ""
	@echo "Building:"
	@echo "  make docker-build         - Build all Docker images"
	@echo "  make docker-build-server  - Build server image only"
	@echo "  make docker-build-client  - Build client image only"
	@echo ""
	@echo "Running:"
	@echo "  make docker-up            - Start all services"
	@echo "  make docker-up-server     - Start server only"
	@echo "  make docker-down          - Stop all services"
	@echo "  make docker-logs          - View logs"
	@echo ""
	@echo "Development:"
	@echo "  make docker-dev           - Start in development mode"
	@echo "  make docker-shell-server  - Open shell in server container"
	@echo "  make docker-shell-client  - Open shell in client container"
	@echo ""
	@echo "Maintenance:"
	@echo "  make docker-clean         - Remove containers and images"
	@echo "  make docker-prune         - Clean up Docker system"
	@echo ""

# Build targets
docker-build:
	docker build --target server -t r-type-server:latest .
	docker build --target client -t r-type-client:latest .

docker-build-server:
	docker build --target server -t r-type-server:latest .

docker-build-client:
	docker build --target client -t r-type-client:latest .

# Run targets
docker-up:
	docker-compose up -d

docker-up-server:
	docker-compose up -d server

docker-down:
	docker-compose down

docker-logs:
	docker-compose logs -f

# Development targets
docker-dev:
	docker-compose -f docker-compose.yml -f docker-compose.dev.yml up

docker-shell-server:
	docker-compose exec server bash

docker-shell-client:
	docker-compose exec client bash

# Maintenance targets
docker-clean:
	docker-compose down -v
	docker rmi r-type-server:latest r-type-client:latest 2>/dev/null || true

docker-prune:
	docker system prune -af
	docker volume prune -f
