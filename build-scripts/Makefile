.PHONY: help docker-build-engine docker-build-engine-debug docker-clean

help:
	@echo "R-Type Docker Build Commands"
	@echo "============================="
	@echo ""
	@echo "Note: Docker is used only for building executables, not for running them."
	@echo "The built engine will be output to build/docker-output/linux/bin/engine"
	@echo ""
	@echo "Building:"
	@echo "  make docker-build-engine        - Build engine executable (Release)"
	@echo "  make docker-build-engine-debug  - Build engine executable (Debug)"
	@echo ""
	@echo "Alternative:"
	@echo "  ./docker-build.sh engine linux        # Build engine (Release)"
	@echo "  ./docker-build.sh engine linux Debug # Build engine (Debug)"
	@echo ""
	@echo "Maintenance:"
	@echo "  make docker-clean              - Clean up Docker build cache"
	@echo ""

# Build targets - output to build/docker-output/linux/bin/engine
docker-build-engine:
	@mkdir -p build/docker-output/linux
	docker build -f build-scripts/Dockerfile --target engine-binary \
		--output build/docker-output/linux \
		--build-arg BUILD_TYPE=Release .
	@echo ""
	@echo "Build complete! Engine is at: build/docker-output/linux/bin/engine"

docker-build-engine-debug:
	@mkdir -p build/docker-output/linux
	docker build -f build-scripts/Dockerfile --target engine-binary \
		--output build/docker-output/linux \
		--build-arg BUILD_TYPE=Debug .
	@echo ""
	@echo "Build complete! Engine is at: build/docker-output/linux/bin/engine"

# Maintenance targets
docker-clean:
	@echo "Cleaning Docker build cache..."
	docker builder prune -f
	@echo "Done!"
