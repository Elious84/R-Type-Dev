# Audio System Test Guide

## Running the Test

```bash
cd engine
./build_and_run_audio_test.sh
```

## Test Sections

The audio test provides 5 interactive sections to test all audio features:

### 1. Main Menu
- Select which test section to run
- Navigate with mouse clicks
- Press ESC to return here from any section

### 2. Basic Audio Test
**Tests:** Sound effect playback, pause, resume, stop

**Controls:**
- `1` - Play click sound
- `2` - Play explosion sound
- `3` - Play laser sound
- `P` - Pause all sounds
- `R` - Resume all sounds
- `S` - Stop all sounds
- `ESC` - Return to main menu

### 3. Music Streaming Test
**Tests:** Background music, looping, volume control

**Controls:**
- `M` - Play/Stop menu music
- `B` - Play/Stop battle music
- `L` - Toggle looping
- `UP/DOWN` - Adjust music volume
- `ESC` - Return to main menu

### 4. Audio Mixing Test
**Tests:** Volume control per category, mixer system

**Features:**
- Master volume slider
- Music volume slider
- SFX volume slider
- Real-time volume adjustment
- Category-based mixing

**Controls:**
- Use mouse to adjust sliders
- `ESC` - Return to main menu

### 5. Advanced Features Test
**Tests:** Pooling, fading, variation, priority

**Controls:**
- `SPACE` - Rapid fire test (tests audio pooling)
- `F` - Fade out music
- `I` - Fade in music
- `V` - Play sound with random pitch/volume
- `H` - Play high priority sound
- `L` - Play low priority sound
- `ESC` - Return to main menu

### 6. 3D Spatial Audio Test
**Tests:** Positional audio, distance attenuation

**Controls:**
- `Arrow Keys` - Move sound source
- `SPACE` - Play spatial sound
- Watch volume change based on distance from center
- `ESC` - Return to main menu

## Audio Assets

The test expects audio files in these locations:

```
engine/assets/sounds/
  ├── click.wav       # UI click sound
  ├── explosion.wav   # Explosion effect
  └── laser.wav       # Laser/weapon sound

engine/assets/music/
  ├── theme.ogg       # Menu/theme music
  └── battle.ogg      # Battle/action music
```

### Getting Audio Assets

**Free sound resources:**
- [Freesound.org](https://freesound.org/) - Community sound library
- [OpenGameArt.org](https://opengameart.org/) - Game assets including audio
- [Kenney.nl](https://kenney.nl/assets) - Free game assets

**Recommended formats:**
- **Sounds:** WAV format (uncompressed, instant playback)
- **Music:** OGG format (compressed, good quality)

**Quick test sounds:**
You can generate simple test sounds using:
- Audacity (free audio editor)
- SFXR/BFXR (retro sound generators)
- Online tone generators

## What Each Test Validates

### Basic Audio
- ✓ Sound loading
- ✓ Sound playback
- ✓ Pause/resume functionality
- ✓ Stop functionality
- ✓ Multiple sound instances

### Music Streaming
- ✓ Music loading
- ✓ Music playback
- ✓ Looping
- ✓ Volume control
- ✓ Start/stop
- ✓ UpdateMusicStream() calls

### Audio Mixing
- ✓ Mixer component
- ✓ Category-based volume
- ✓ Master volume control
- ✓ Real-time volume changes
- ✓ UI integration

### Advanced Features
- ✓ Audio pooling (prevents clipping)
- ✓ Fade in/out
- ✓ Random pitch variation
- ✓ Random volume variation
- ✓ Priority system
- ✓ Smooth transitions

### Spatial Audio
- ✓ 3D positioning
- ✓ Distance attenuation
- ✓ Volume falloff
- ✓ Listener/emitter system
- ✓ Real-time position updates

## Troubleshooting

### Test crashes on startup
- Check that all audio components are registered
- Verify systems are registered correctly
- Ensure Raylib audio is initialized

### No sound playing
- Check audio files exist in assets/ directory
- Verify file paths are correct
- Check system audio is not muted
- Verify Raylib audio device initialized

### Sounds cut off or clip
- Use audio pooling for rapid-fire sounds
- Limit concurrent sounds
- Check audio mixer volumes

### Music doesn't loop
- Verify `loop = true` in music_stream component
- Check UpdateMusicStream() is called every frame
- Ensure music is marked as playing

### Fade not working
- Set `active = true` on audio_fade component
- Check fade speed is reasonable (0.5-2.0)
- Verify delta time is being used

## Expected Output

When running correctly, you should see:

```
=== Audio System Test Started ===
Note: This test requires audio files in assets/ directory
Expected files:
  - assets/sounds/click.wav
  - assets/sounds/explosion.wav
  - assets/sounds/laser.wav
  - assets/music/theme.ogg
  - assets/music/battle.ogg

Audio device initialized
```

Then a window opens with the main menu showing 5 test sections.

## Performance Metrics

The test displays:
- FPS counter (top right)
- Current section (top left)
- Real-time volume levels
- Distance calculations (spatial audio)

Target: 60 FPS with all audio playing

## Integration Testing

This test validates:
1. Component registration
2. System registration
3. Component interaction
4. System execution order
5. UI integration
6. Real-time updates
7. Resource management

## Next Steps

After validating the audio system:
1. Add your game-specific sounds
2. Create audio entities for game events
3. Integrate with game state
4. Add audio triggers for collisions, UI, etc.
5. Configure mixer for your game's needs

## Notes

- The test runs without audio files (won't crash)
- Missing files will show error messages in console
- All features work independently
- Can test individual sections
- Safe to close window at any time
