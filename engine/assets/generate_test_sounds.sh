#!/bin/bash

# Generate simple test audio files using sox
# Install sox first: sudo pacman -S sox (or apt-get, yum, etc.)

echo "=== Generating Test Audio Files ==="

# Check if sox is installed
if ! command -v sox &> /dev/null; then
    echo "ERROR: sox is not installed"
    echo ""
    echo "Install sox:"
    echo "  Arch Linux:   sudo pacman -S sox"
    echo "  Ubuntu/Debian: sudo apt-get install sox"
    echo "  Fedora:       sudo dnf install sox"
    echo "  macOS:        brew install sox"
    echo ""
    echo "Or download audio files manually from:"
    echo "  - https://freesound.org/"
    echo "  - https://opengameart.org/"
    echo "  - https://kenney.nl/assets"
    exit 1
fi

# Create directories
mkdir -p sounds music

echo "Generating sound effects..."

# Click sound - short high beep
sox -n sounds/click.wav synth 0.1 sine 1200 fade 0 0.1 0.05
echo "  ✓ click.wav"

# Explosion sound - low rumble with fade
sox -n sounds/explosion.wav synth 1.5 sine 100 sine 150 sine 80 fade 0 1.5 0.8
echo "  ✓ explosion.wav"

# Laser sound - descending tone
sox -n sounds/laser.wav synth 0.4 sine 800:200 fade 0 0.4 0.1
echo "  ✓ laser.wav"

echo ""
echo "Generating music..."

# Theme music - simple chord progression (C major)
sox -n music/theme.ogg synth 30 sine 261.63 sine 329.63 sine 392.00 fade 0.5 30 0.5
echo "  ✓ theme.ogg"

# Battle music - more intense (A minor)
sox -n music/battle.ogg synth 30 sine 220.00 sine 261.63 sine 329.63 fade 0.5 30 0.5
echo "  ✓ battle.ogg"

echo ""
echo "=== Audio files generated successfully! ==="
echo ""
echo "Files created:"
echo "  sounds/click.wav"
echo "  sounds/explosion.wav"
echo "  sounds/laser.wav"
echo "  music/theme.ogg"
echo "  music/battle.ogg"
echo ""
echo "Run the audio test: cd .. && ./build_and_run_audio_test.sh"
