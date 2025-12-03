# Docker Quick Reference

## Essential Commands

### Build
```bash
# Build everything
docker-compose build
make docker-build

# Build specific service
docker-compose build server
docker-compose build client

# Build from scratch (no cache)
docker-compose build --no-cache
```

### Run
```bash
# Start all services
docker-compose up

# Start in background
docker-compose up -d

# Start specific service
docker-compose up server

# Start with rebuild
docker-compose up --build
```

### Stop
```bash
# Stop all services
docker-compose down

# Stop and remove volumes
docker-compose down -v

# Stop specific service
docker-compose stop server
```

### Logs
```bash
# View all logs
docker-compose logs

# Follow logs (live)
docker-compose logs -f

# Specific service
docker-compose logs -f server

# Last 100 lines
docker-compose logs --tail=100
```

### Development
```bash
# Development mode (live reload)
docker-compose -f docker-compose.yml -f docker-compose.dev.yml up
make docker-dev

# Shell access
docker-compose exec server bash
docker-compose exec client bash
make docker-shell-server
```

### Maintenance
```bash
# Remove containers and images
docker-compose down
docker rmi r-type-server:latest r-type-client:latest

# Clean everything
docker system prune -af
docker volume prune -f
make docker-prune

# View running containers
docker ps

# View all containers
docker ps -a

# View images
docker images
```

## Platform-Specific

### Linux/macOS
```bash
./docker-build.sh all
./test-docker.sh
chmod +x *.sh
```

### Windows
```cmd
docker-build.bat all
test-docker.bat
```

## Common Workflows

### First Time Setup
```bash
# 1. Test Docker installation
./test-docker.sh  # or test-docker.bat

# 2. Build images
docker-compose build

# 3. Start services
docker-compose up
```

### Daily Development
```bash
# Start dev mode
make docker-dev

# Or manually
docker-compose -f docker-compose.yml -f docker-compose.dev.yml up

# View logs in another terminal
docker-compose logs -f
```

### Testing Changes
```bash
# Rebuild and restart
docker-compose up --build

# Or rebuild specific service
docker-compose build server
docker-compose up server
```

### Debugging
```bash
# Shell into running container
docker-compose exec server bash

# Run command in container
docker-compose exec server ls -la /app

# View container logs
docker-compose logs server

# Inspect container
docker inspect r-type-server
```

### Clean Slate
```bash
# Remove everything and start fresh
docker-compose down -v
docker system prune -af
docker-compose up --build
```

## Port Mappings

- Server: `8080:8080` (host:container)
- Client: No ports exposed (GUI app)

Change in `docker-compose.yml`:
```yaml
ports:
  - "9000:8080"  # Use port 9000 on host
```

## Environment Variables

### Server
```bash
docker-compose up -e LOG_LEVEL=debug
```

### Client
```bash
docker-compose up -e SERVER_HOST=192.168.1.100 -e SERVER_PORT=8080
```

Or in `docker-compose.yml`:
```yaml
environment:
  - LOG_LEVEL=debug
  - SERVER_HOST=server
```

## Volumes

### Mount config files
```yaml
volumes:
  - ./config:/app/config:ro
```

### Mount data directory
```yaml
volumes:
  - ./data:/app/data
```

## Troubleshooting Quick Fixes

### Port already in use
```bash
# Find process
netstat -tulpn | grep 8080  # Linux
netstat -ano | findstr :8080  # Windows

# Use different port
docker run -p 9000:8080 r-type-server:latest
```

### Build cache issues
```bash
docker builder prune -a
docker-compose build --no-cache
```

### Permission denied
```bash
chmod +x docker-build.sh test-docker.sh
```

### Container won't start
```bash
# Check logs
docker-compose logs server

# Check if port is available
docker-compose ps
```

### Out of disk space
```bash
docker system df  # Check usage
docker system prune -af  # Clean up
docker volume prune -f  # Remove volumes
```

## Make Commands

```bash
make help                 # Show all commands
make docker-build         # Build images
make docker-up            # Start services
make docker-down          # Stop services
make docker-logs          # View logs
make docker-dev           # Development mode
make docker-shell-server  # Server shell
make docker-clean         # Remove images
make docker-prune         # Clean system
```

## Documentation

- **DOCKER.md** - Complete guide
- **WINDOWS.md** - Windows-specific help
- **README.md** - Project overview
- **DOCKER_SETUP_SUMMARY.md** - What was added

## Getting Help

```bash
# Docker help
docker --help
docker-compose --help

# Test setup
./test-docker.sh  # or test-docker.bat

# Check Docker status
docker version
docker info
docker-compose version
```
