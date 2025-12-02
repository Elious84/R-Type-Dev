# Audio Management System Documentation

## Overview

Complete ECS-based audio system with support for sound effects, music streaming, 3D positional audio, audio mixing, and event-triggered sounds.

## Components

### audio_source
Plays sound effects (short audio clips).

**Fields:**
- `sound`: Raylib Sound object
- `soundPath`: Path to sound file
- `volume`: Volume (0.0 to 1.0)
- `pitch`: Pitch (0.5 to 2.0)
- `isLoaded`: Is sound loaded
- `playOnce`: Play once then stop
- `autoPlay`: Play automatically when loaded

**Usage:**
```cpp
auto sfx = registry.spawnEntity();
registry.addComponent(sfx, COMPONENT::audio_source{"sounds/explosion.wav", 0.8f, 1.0f});
registry.addComponent(sfx, COMPONENT::audio_category{COMPONENT::audio_category::Category::SFX});
```

### music_stream
Plays background music (streamed audio).

**Fields:**
- `music`: Raylib Music object
- `musicPath`: Path to music file
- `volume`: Volume (0.0 to 1.0)
- `isLoaded`: Is music loaded
- `isPlaying`: Is currently playing
- `loop`: Loop the music

**Usage:**
```cpp
auto bgMusic = registry.spawnEntity();
registry.addComponent(bgMusic, COMPONENT::music_stream{"music/theme.ogg", 0.7f, true});
```

### audio_mixer
Controls volume for different audio categories.

**Fields:**
- `masterVolume`: Master volume (0-1)
- `musicVolume`: Music volume (0-1)
- `sfxVolume`: SFX volume (0-1)
- `voiceVolume`: Voice volume (0-1)
- `ambientVolume`: Ambient volume (0-1)
- `masterMuted`: Master mute
- `musicMuted`: Music mute
- `sfxMuted`: SFX mute

**Usage:**
```cpp
auto mixer = registry.spawnEntity();
auto& mix = registry.addComponent(mixer, COMPONENT::audio_mixer{});
// Adjust volumes
auto& mixers = registry.getComponents<COMPONENT::audio_mixer>();
(*mixers[static_cast<size_t>(mixer)]).musicVolume = 0.5f;
```

### audio_category
Tags audio by type for mixer control.

**Categories:**
- `MASTER`: Master audio
- `MUSIC`: Background music
- `SFX`: Sound effects
- `VOICE`: Voice/dialogue
- `AMBIENT`: Ambient sounds
- `UI`: UI sounds

### audio_emitter
3D positional audio source.

**Fields:**
- `x, y, z`: 3D position
- `maxDistance`: Max hearing distance
- `rolloff`: Volume falloff rate
- `is3D`: Use 3D positioning

### audio_listener
Represents the "ear" for 3D audio.

**Fields:**
- `masterVolume`: Master volume multiplier
- `muted`: Is audio muted

### audio_trigger
Triggers audio playback on events.

**Trigger Types:**
- `ON_COLLISION`: Play on collision
- `ON_SPAWN`: Play when entity spawns
- `ON_DESTROY`: Play when entity destroyed
- `ON_BUTTON_CLICK`: Play on UI button click
- `ON_HOVER`: Play on hover
- `MANUAL`: Manual trigger

## Systems

### audio_init_system()
Initializes Raylib audio device. Call once at startup.

```cpp
SYSTEM::audio_init_system();
```

### audio_cleanup_system()
Unloads all audio and closes device. Call at shutdown.

```cpp
auto& sources = registry.getComponents<COMPONENT::audio_source>();
auto& music = registry.getComponents<COMPONENT::music_stream>();
SYSTEM::audio_cleanup_system(registry, sources, music);
```

### audio_source_load_system()
Loads sound files for audio_source components.

### music_stream_load_system()
Loads music files for music_stream components.

### audio_source_playback_system()
Plays sounds with mixer volume applied.

### music_stream_playback_system()
Updates and plays music streams with mixer volume.

### audio_3d_system()
Calculates volume based on distance from listener.

### audio_trigger_system()
Triggers audio playback based on events.

## Complete Example

```cpp
#include "aud_audio.hpp"
#include "aud_audio_sys.hpp"

// Initialize
SYSTEM::audio_init_system();

rtype::engine::Registry registry;
registry.registerComponent<COMPONENT::audio_source>();
registry.registerComponent<COMPONENT::music_stream>();
registry.registerComponent<COMPONENT::audio_mixer>();
registry.registerComponent<COMPONENT::audio_category>();

// Register systems
registry.addSystem<COMPONENT::audio_source>(SYSTEM::audio_source_load_system);
registry.addSystem<COMPONENT::music_stream>(SYSTEM::music_stream_load_system);
registry.addSystem<COMPONENT::audio_source, COMPONENT::audio_category, COMPONENT::audio_mixer>(
    SYSTEM::audio_source_playback_system);
registry.addSystem<COMPONENT::music_stream, COMPONENT::audio_mixer>(
    SYSTEM::music_stream_playback_system);

// Create mixer
auto mixer = registry.spawnEntity();
registry.addComponent(mixer, COMPONENT::audio_mixer{});

// Create background music
auto bgMusic = registry.spawnEntity();
registry.addComponent(bgMusic, COMPONENT::music_stream{"music/theme.ogg", 0.7f, true});
auto& musicComps = registry.getComponents<COMPONENT::music_stream>();
(*musicComps[static_cast<size_t>(bgMusic)]).isPlaying = true;

// Create sound effect
auto explosionSfx = registry.spawnEntity();
registry.addComponent(explosionSfx, COMPONENT::audio_source{"sounds/explosion.wav", 0.8f});
registry.addComponent(explosionSfx, COMPONENT::audio_category{
    COMPONENT::audio_category::Category::SFX
});

// Play sound
auto& sources = registry.getComponents<COMPONENT::audio_source>();
if (sources[static_cast<size_t>(explosionSfx)] && 
    (*sources[static_cast<size_t>(explosionSfx)]).isLoaded) {
    PlaySound((*sources[static_cast<size_t>(explosionSfx)]).sound);
}

// Game loop
while (!WindowShouldClose()) {
    registry.runSystems();
    // ... rendering ...
}

// Cleanup
SYSTEM::audio_cleanup_system(registry, sources, musicComps);
```

## Integration with UI

Connect audio mixer to UI sliders:

```cpp
// Volume slider callback
volumeSlider.onValueChanged = [&registry, mixer](float value) {
    auto& mixers = registry.getComponents<COMPONENT::audio_mixer>();
    if (mixers[static_cast<size_t>(mixer)]) {
        (*mixers[static_cast<size_t>(mixer)]).masterVolume = value / 100.0f;
    }
};
```

## Supported Audio Formats

Raylib supports:
- **WAV**: Uncompressed (best for SFX)
- **OGG**: Compressed (best for music)
- **MP3**: Compressed
- **FLAC**: Lossless
- **XM/MOD**: Tracker formats

## Best Practices

1. **Use WAV for short SFX** (< 1 second)
2. **Use OGG for music** (compressed, good quality)
3. **Preload frequently used sounds** at startup
4. **Use audio categories** for organized volume control
5. **Limit concurrent sounds** to avoid audio clipping
6. **Use 3D audio** for spatial immersion
7. **Provide mute options** for accessibility

## Performance Tips

- Preload all sounds at startup
- Use streaming for long audio (music)
- Limit max concurrent sounds (8-16)
- Unload unused audio
- Use lower sample rates for SFX (22kHz)
- Use mono for non-positional audio

## Common Patterns

### Button Click Sound
```cpp
auto clickSfx = registry.spawnEntity();
registry.addComponent(clickSfx, COMPONENT::audio_source{"ui/click.wav"});
registry.addComponent(clickSfx, COMPONENT::audio_category{Category::UI});
registry.addComponent(clickSfx, COMPONENT::audio_trigger{TriggerType::ON_BUTTON_CLICK});
```

### Looping Ambient Sound
```cpp
auto ambient = registry.spawnEntity();
registry.addComponent(ambient, COMPONENT::music_stream{"ambient/wind.ogg", 0.3f, true});
registry.addComponent(ambient, COMPONENT::audio_category{Category::AMBIENT});
```

### Explosion with 3D Audio
```cpp
auto explosion = registry.spawnEntity();
registry.addComponent(explosion, COMPONENT::audio_source{"sfx/explosion.wav"});
registry.addComponent(explosion, COMPONENT::audio_emitter{x, y, 0});
registry.addComponent(explosion, COMPONENT::audio_category{Category::SFX});
```

## Troubleshooting

**No sound playing?**
- Check audio device is initialized
- Verify file paths are correct
- Check volume levels (not muted)
- Ensure sound is loaded (isLoaded = true)

**Crackling/popping?**
- Too many concurrent sounds
- Buffer size too small
- CPU overload

**Music not looping?**
- Set `loop = true` in music_stream
- Call UpdateMusicStream() every frame

### audio_pool
Manages sound instance pooling to prevent audio clipping.

**Fields:**
- `maxConcurrent`: Max simultaneous plays
- `currentPlaying`: Current playing count
- `minInterval`: Min time between plays (seconds)
- `lastPlayTime`: Last play timestamp

**Usage:**
```cpp
auto rapidFire = registry.spawnEntity();
registry.addComponent(rapidFire, COMPONENT::audio_source{"sounds/laser.wav"});
registry.addComponent(rapidFire, COMPONENT::audio_pool{4, 0.05f}); // Max 4, 50ms interval
```

### audio_fade
Smooth volume transitions for audio.

**Fields:**
- `targetVolume`: Target volume (0-1)
- `fadeSpeed`: Fade rate (units per second)
- `active`: Is fading active
- `stopOnComplete`: Stop audio when fade completes

**Usage:**
```cpp
auto bgMusic = registry.spawnEntity();
registry.addComponent(bgMusic, COMPONENT::music_stream{"music/theme.ogg"});
auto& fade = registry.addComponent(bgMusic, COMPONENT::audio_fade{0.0f, 0.5f});
fade.active = true; // Start fade out
fade.stopOnComplete = true;
```

### audio_priority
Playback priority for sound management.

**Levels:**
- `LOW`: Background, ambient sounds
- `NORMAL`: Regular gameplay sounds
- `HIGH`: Important events
- `CRITICAL`: Player death, boss sounds

**Usage:**
```cpp
auto explosion = registry.spawnEntity();
registry.addComponent(explosion, COMPONENT::audio_source{"sounds/explosion.wav"});
registry.addComponent(explosion, COMPONENT::audio_priority{
    COMPONENT::audio_priority::Level::HIGH
});
```

### audio_variation
Randomizes sound properties for variety.

**Fields:**
- `pitchMin/Max`: Pitch multiplier range
- `volumeMin/Max`: Volume multiplier range

**Usage:**
```cpp
auto footstep = registry.spawnEntity();
registry.addComponent(footstep, COMPONENT::audio_source{"sounds/step.wav"});
registry.addComponent(footstep, COMPONENT::audio_variation{0.9f, 1.1f, 0.8f, 1.0f});
```

### audio_loop_points
Custom loop regions for music (intro + loop).

**Fields:**
- `loopStart`: Loop start time (seconds)
- `loopEnd`: Loop end time (seconds)
- `useLoopPoints`: Enable custom loop points

**Usage:**
```cpp
auto bossMusic = registry.spawnEntity();
registry.addComponent(bossMusic, COMPONENT::music_stream{"music/boss.ogg"});
auto& loop = registry.addComponent(bossMusic, COMPONENT::audio_loop_points{5.0f, 60.0f});
loop.useLoopPoints = true; // Play intro once, then loop 5s-60s
```

## Systems (Extended)

### audio_pool_system()
Manages sound pooling to prevent audio clipping.

### audio_fade_system()
Handles smooth volume transitions.

### audio_variation_system()
Applies random variations to sound properties.

### audio_loop_points_system()
Manages custom loop regions for music.

## Testing

Run the comprehensive audio test:
```bash
./build/main_audio_test
```

This test covers:
1. Basic audio playback (SFX)
2. Music streaming
3. Audio mixing & categories
4. Advanced features (pooling, fading, variation)
5. 3D spatial audio

## Future Enhancements

- Audio ducking (lower music when SFX plays)
- Crossfading between music tracks
- Audio effects (reverb, echo, filters)
- Dynamic music system (layers, stems)
- Lip-sync for dialogue
- Audio occlusion (walls block sound)
