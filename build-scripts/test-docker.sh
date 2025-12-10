#!/bin/bash

# Docker setup test script
# Verifies that Docker images build and run correctly

set -e

echo "=== R-Type Docker Setup Test ==="
echo ""

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Test counter
TESTS_PASSED=0
TESTS_FAILED=0

# Helper functions
pass() {
    echo -e "${GREEN}✓${NC} $1"
    ((TESTS_PASSED++))
}

fail() {
    echo -e "${RED}✗${NC} $1"
    ((TESTS_FAILED++))
}

info() {
    echo -e "${YELLOW}ℹ${NC} $1"
}

# Check prerequisites
echo "Checking prerequisites..."

if command -v docker &> /dev/null; then
    pass "Docker is installed"
else
    fail "Docker is not installed"
    exit 1
fi

if command -v docker-compose &> /dev/null; then
    pass "Docker Compose is installed"
else
    fail "Docker Compose is not installed"
    exit 1
fi

if docker info &> /dev/null; then
    pass "Docker daemon is running"
else
    fail "Docker daemon is not running"
    exit 1
fi

echo ""
echo "Building Docker images..."
echo ""

# Build server
info "Building server image..."
if docker build --target server -t r-type-server:test . > /tmp/docker-build-server.log 2>&1; then
    pass "Server image built successfully"
else
    fail "Server image build failed"
    echo "Check /tmp/docker-build-server.log for details"
    exit 1
fi

# Build client
info "Building client image..."
if docker build --target client -t r-type-client:test . > /tmp/docker-build-client.log 2>&1; then
    pass "Client image built successfully"
else
    fail "Client image build failed"
    echo "Check /tmp/docker-build-client.log for details"
    exit 1
fi

echo ""
echo "Testing images..."
echo ""

# Test server image
info "Testing server image..."
if docker run --rm r-type-server:test echo "Server container works" > /dev/null 2>&1; then
    pass "Server container runs successfully"
else
    fail "Server container failed to run"
fi

# Test client image
info "Testing client image..."
if docker run --rm r-type-client:test echo "Client container works" > /dev/null 2>&1; then
    pass "Client container runs successfully"
else
    fail "Client container failed to run"
fi

# Check image sizes
echo ""
echo "Image information:"
docker images | grep "r-type.*test"

# Cleanup
echo ""
info "Cleaning up test images..."
docker rmi r-type-server:test r-type-client:test > /dev/null 2>&1 || true

echo ""
echo "=== Test Summary ==="
echo -e "Passed: ${GREEN}${TESTS_PASSED}${NC}"
echo -e "Failed: ${RED}${TESTS_FAILED}${NC}"
echo ""

if [ $TESTS_FAILED -eq 0 ]; then
    echo -e "${GREEN}All tests passed!${NC}"
    echo ""
    echo "You can now run:"
    echo "  docker-compose up --build"
    exit 0
else
    echo -e "${RED}Some tests failed!${NC}"
    exit 1
fi
