# Audio System - Quick Reference

## Component Overview

| Component | Purpose | Common Use Cases |
|-----------|---------|------------------|
| `audio_source` | Sound effects | Explosions, gunshots, UI clicks |
| `music_stream` | Background music | Menu theme, level music |
| `audio_mixer` | Volume control | Settings menu, master volume |
| `audio_category` | Sound grouping | SFX, Music, UI, Voice, Ambient |
| `audio_emitter` | 3D positioning | Spatial sounds in game world |
| `audio_listener` | Audio receiver | Player/camera position |
| `audio_trigger` | Event-based audio | Collision sounds, button clicks |
| `audio_pool` | Instance management | Rapid-fire weapons, footsteps |
| `audio_fade` | Volume transitions | Music crossfade, fade out |
| `audio_priority` | Playback priority | Important vs background sounds |
| `audio_variation` | Randomization | Varied explosions, footsteps |
| `audio_loop_points` | Custom loops | Intro + loop music |

## Quick Setup

### Basic Sound Effect
```cpp
auto sfx = registry.spawnEntity();
registry.addComponent(sfx, COMPONENT::audio_source{"sounds/explosion.wav", 0.8f});
registry.addComponent(sfx, COMPONENT::audio_category{COMPONENT::audio_category::Category::SFX});

// Play it
auto& sources = registry.getComponents<COMPONENT::audio_source>();
if (sources[static_cast<size_t>(sfx)]->isLoaded) {
    PlaySound(sources[static_cast<size_t>(sfx)]->sound);
}
```

### Background Music
```cpp
auto music = registry.spawnEntity();
registry.addComponent(music, COMPONENT::music_stream{"music/theme.ogg", 0.7f, true});

// Start playing
auto& musicStreams = registry.getComponents<COMPONENT::music_stream>();
(*musicStreams[static_cast<size_t>(music)]).isPlaying = true;
```

### Audio Mixer
```cpp
auto mixer = registry.spawnEntity();
auto& mix = registry.addComponent(mixer, COMPONENT::audio_mixer{});
mix.masterVolume = 0.8f;
mix.musicVolume = 0.6f;
mix.sfxVolume = 0.9f;
```

### Rapid-Fire Sound (Pooling)
```cpp
auto laser = registry.spawnEntity();
registry.addComponent(laser, COMPONENT::audio_source{"sounds/laser.wav"});
registry.addComponent(laser, COMPONENT::audio_pool{4, 0.05f}); // 4 instances, 50ms interval
```

### Fade Out Music
```cpp
auto& fade = registry.addComponent(musicEntity, COMPONENT::audio_fade{0.0f, 0.5f});
fade.active = true;
fade.stopOnComplete = true;
```

### Random Sound Variation
```cpp
auto footstep = registry.spawnEntity();
registry.addComponent(footstep, COMPONENT::audio_source{"sounds/step.wav"});
registry.addComponent(footstep, COMPONENT::audio_variation{0.9f, 1.1f}); // ±10% pitch
```

### 3D Spatial Audio
```cpp
auto spatialSound = registry.spawnEntity();
registry.addComponent(spatialSound, COMPONENT::audio_source{"sounds/ambient.wav"});
registry.addComponent(spatialSound, COMPONENT::audio_emitter{x, y, 0.0f});

auto listener = registry.spawnEntity();
registry.addComponent(listener, COMPONENT::audio_listener{});
```

### Custom Music Loop
```cpp
auto bossMusic = registry.spawnEntity();
registry.addComponent(bossMusic, COMPONENT::music_stream{"music/boss.ogg"});
auto& loop = registry.addComponent(bossMusic, COMPONENT::audio_loop_points{5.0f, 60.0f});
loop.useLoopPoints = true; // Intro 0-5s, loop 5-60s
```

## System Registration

```cpp
// Register components
registry.registerComponent<COMPONENT::audio_source>();
registry.registerComponent<COMPONENT::music_stream>();
registry.registerComponent<COMPONENT::audio_mixer>();
registry.registerComponent<COMPONENT::audio_category>();
registry.registerComponent<COMPONENT::audio_pool>();
registry.registerComponent<COMPONENT::audio_fade>();
registry.registerComponent<COMPONENT::audio_variation>();

// Register systems
registry.addSystem<COMPONENT::audio_source>(SYSTEM::audio_source_load_system);
registry.addSystem<COMPONENT::music_stream>(SYSTEM::music_stream_load_system);
registry.addSystem<COMPONENT::audio_source, COMPONENT::audio_category, COMPONENT::audio_mixer>(
    SYSTEM::audio_source_playback_system);
registry.addSystem<COMPONENT::music_stream, COMPONENT::audio_mixer>(
    SYSTEM::music_stream_playback_system);
registry.addSystem<COMPONENT::audio_pool, COMPONENT::audio_source>(
    SYSTEM::audio_pool_system);
registry.addSystem<COMPONENT::audio_fade, COMPONENT::audio_source, COMPONENT::music_stream>(
    SYSTEM::audio_fade_system);
registry.addSystem<COMPONENT::audio_variation, COMPONENT::audio_source>(
    SYSTEM::audio_variation_system);
```

## Common Patterns

### UI Button Click
```cpp
auto clickSfx = registry.spawnEntity();
registry.addComponent(clickSfx, COMPONENT::audio_source{"ui/click.wav", 1.0f});
registry.addComponent(clickSfx, COMPONENT::audio_category{Category::UI});
registry.addComponent(clickSfx, COMPONENT::audio_trigger{TriggerType::ON_BUTTON_CLICK});
```

### Explosion with Priority
```cpp
auto explosion = registry.spawnEntity();
registry.addComponent(explosion, COMPONENT::audio_source{"sfx/explosion.wav"});
registry.addComponent(explosion, COMPONENT::audio_priority{Level::HIGH});
registry.addComponent(explosion, COMPONENT::audio_category{Category::SFX});
```

### Looping Ambient Sound
```cpp
auto ambient = registry.spawnEntity();
registry.addComponent(ambient, COMPONENT::music_stream{"ambient/wind.ogg", 0.3f, true});
registry.addComponent(ambient, COMPONENT::audio_category{Category::AMBIENT});
```

### Varied Footsteps
```cpp
auto footstep = registry.spawnEntity();
registry.addComponent(footstep, COMPONENT::audio_source{"sfx/footstep.wav"});
registry.addComponent(footstep, COMPONENT::audio_variation{0.85f, 1.15f, 0.9f, 1.0f});
registry.addComponent(footstep, COMPONENT::audio_pool{3, 0.2f});
```

## Audio Categories

| Category | Typical Volume | Use For |
|----------|---------------|---------|
| `MASTER` | 100% | Overall control |
| `MUSIC` | 60-80% | Background music |
| `SFX` | 80-100% | Sound effects |
| `VOICE` | 100% | Dialogue, narration |
| `AMBIENT` | 40-60% | Environmental sounds |
| `UI` | 80-100% | Menu sounds, clicks |

## Performance Tips

1. **Preload frequently used sounds** at startup
2. **Use audio pooling** for rapid-fire sounds (4-8 instances)
3. **Limit concurrent sounds** to 16-32 total
4. **Use OGG for music** (compressed, good quality)
5. **Use WAV for SFX** (< 1 second, instant playback)
6. **Lower sample rates** for non-critical sounds (22kHz)
7. **Use mono** for non-positional audio

## Troubleshooting

| Problem | Solution |
|---------|----------|
| No sound | Check audio device initialized, file paths correct |
| Crackling | Too many concurrent sounds, reduce or use pooling |
| Music not looping | Set `loop = true` in music_stream |
| Volume too low | Check mixer volumes, category volumes |
| Fade not working | Set `active = true` on audio_fade |
| Variation not applied | Apply before playing sound |

## File Format Support

- **WAV**: Uncompressed (best for SFX < 1s)
- **OGG**: Compressed (best for music)
- **MP3**: Compressed (widely supported)
- **FLAC**: Lossless (high quality, large files)

## Testing

Run the comprehensive test:
```bash
./build/main_audio_test
```

Test sections:
1. Basic Audio - Sound effect playback
2. Music Streaming - Background music control
3. Audio Mixing - Volume control per category
4. Advanced Features - Pooling, fading, variation
5. Spatial Audio - 3D positional audio
