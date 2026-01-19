# Audio Assets for Testing

This directory contains audio files used by the audio test program.

## Required Files

### Sounds (assets/sounds/)
- `click.wav` - UI click sound (short, < 0.5s)
- `explosion.wav` - Explosion effect (0.5-2s)
- `laser.wav` - Laser/weapon sound (0.2-1s)

### Music (assets/music/)
- `theme.ogg` - Menu/theme music (looping)
- `battle.ogg` - Battle/action music (looping)

## Getting Audio Files

### Free Resources
1. **Freesound.org** - https://freesound.org/
   - Search for "click", "explosion", "laser"
   - Filter by license (CC0 or CC-BY)
   - Download WAV format

2. **OpenGameArt.org** - https://opengameart.org/
   - Browse sound effects and music
   - Many CC0 licensed assets

3. **Kenney.nl** - https://kenney.nl/assets
   - Free game assets including audio
   - No attribution required

### Quick Test Sounds

**Easiest method - Use the generator script:**
```bash
cd games/rtype/assets
./generate_test_sounds.sh
```

This will create simple test sounds using sox (must be installed).

**Manual methods:**

**Using Audacity (free):**
1. Generate → Tone → 440 Hz, 0.5s → Export as WAV
2. Repeat for different frequencies/durations
3. Name them click.wav, explosion.wav, laser.wav

**Using online generators:**
- https://www.audiocheck.net/audiofrequencysignalgenerator_sinetone.php
- Generate tones and save as WAV

**Using command line (Linux with sox):**
```bash
# Install sox
sudo pacman -S sox  # or apt-get, yum, etc.

# Run the generator script
cd games/rtype/assets
./generate_test_sounds.sh
```

## File Format Recommendations

### For Sound Effects (SFX)
- **Format:** WAV (uncompressed)
- **Sample Rate:** 22050 Hz or 44100 Hz
- **Channels:** Mono (for non-positional) or Stereo
- **Bit Depth:** 16-bit
- **Duration:** < 2 seconds for most effects

### For Music
- **Format:** OGG Vorbis (compressed)
- **Sample Rate:** 44100 Hz
- **Channels:** Stereo
- **Bitrate:** 128-192 kbps
- **Duration:** Any (will loop)

## Testing Without Audio Files

The audio test will run without audio files - it just won't play any sounds. You'll see error messages in the console like:

```
Failed to load sound: assets/sounds/click.wav
Failed to load music: assets/music/theme.ogg
```

This is normal and won't crash the program. The test is still useful for:
- Testing UI navigation
- Testing system integration
- Verifying component registration
- Checking for crashes or errors

## License Note

Make sure any audio files you add comply with your project's license. For open source projects, use:
- CC0 (Public Domain)
- CC-BY (Attribution required)
- CC-BY-SA (Attribution + Share Alike)

Avoid:
- Copyrighted commercial music
- Sounds with NC (Non-Commercial) restrictions if your project is commercial
