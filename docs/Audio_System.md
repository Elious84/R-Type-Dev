# Audio System Documentation

## Table of Contents
1. [Overview](#overview)
2. [Core Concepts](#core-concepts)
3. [Audio Components](#audio-components)
4. [Audio Systems](#audio-systems)
5. [Usage Examples](#usage-examples)
6. [Best Practices](#best-practices)

---

## Overview

The R-Type engine features a comprehensive audio system built on the Entity-Component-System (ECS) architecture using **Raylib's audio engine**. It provides sound effects, background music, 3D positional audio, volume mixing, audio pooling, and advanced features like fade effects and audio variations.

### Key Features
- **Sound effects** - Short audio clips for gameplay events
- **Background music** - Streaming music with loop support
- **Audio mixer** - Volume control by category (music, SFX, voice, etc.)
- **3D positional audio** - Distance-based volume attenuation
- **Audio pooling** - Prevents audio clipping with concurrent sound management
- **Fade effects** - Smooth volume transitions (fade in/out)
- **Audio variation** - Randomized pitch/volume for variety
- **Loop points** - Custom loop regions for seamless music loops
- **Priority system** - Important sounds take precedence
- **Category tagging** - Organize audio by type (music, SFX, UI, etc.)
- **Trigger system** - Event-based audio playback

---

## Core Concepts

### Audio Types

The system distinguishes between two main audio types:

1. **Audio Source (Sound)** - Short sound effects loaded into memory
   - Fast playback
   - Can play multiple instances simultaneously
   - Good for: SFX, UI sounds, voice clips
   - Examples: gunfire, explosions, button clicks

2. **Music Stream** - Long audio files streamed from disk
   - Memory efficient for long tracks
   - Typically only one plays at a time
   - Good for: background music, ambient loops
   - Examples: menu music, level themes

### Audio Categories

Audio is organized by category for volume control:
- `MASTER` - Master volume control
- `MUSIC` - Background music
- `SFX` - Sound effects
- `VOICE` - Character voice/dialogue
- `AMBIENT` - Ambient sounds
- `UI` - User interface sounds

### Audio Pipeline

1. **Initialization** - Initialize audio device (`audio_init_system`)
2. **Loading** - Load audio files from disk
3. **Processing** - Apply effects, variations, 3D positioning
4. **Playback** - Play sounds with proper volume/pitch
5. **Mixing** - Combine all audio sources with category volumes
6. **Cleanup** - Unload audio and close device

---

## Audio Components

### Audio Source Component

**File:** `engine/components/include/aud_audio.hpp`

Plays short sound effects.

```cpp
#include "aud_audio.hpp"

// Create audio source
auto audioSrc = rtype::engine::component::audio_source(
    "assets/sounds/shoot.wav",
    1.0f,  // Volume (0.0-1.0)
    1.0f   // Pitch (0.5-2.0)
);

// Configure playback
audioSrc.playOnce = true;   // Play once then stop
audioSrc.autoPlay = false;  // Don't play automatically when loaded

// Modify properties
audioSrc.volume = 0.8f;
audioSrc.pitch = 1.2f;  // Higher pitch = faster/higher sound

// Check if loaded
if (audioSrc.isLoaded) {
    PlaySound(audioSrc.sound);
}
```

**Properties:**
- `sound` (Sound) - Raylib sound handle
- `soundPath` (std::string) - Path to sound file
- `volume` (float) - Volume (0.0 to 1.0)
- `pitch` (float) - Pitch multiplier (0.5 to 2.0)
- `isLoaded` (bool) - Is sound loaded in memory
- `playOnce` (bool) - Play once then stop
- `autoPlay` (bool) - Play automatically when loaded

**Supported Formats:** WAV, OGG, MP3, FLAC, XM, MOD

---

### Music Stream Component

**File:** `engine/components/include/aud_audio.hpp`

Streams background music from disk.

```cpp
#include "aud_audio.hpp"

// Create music stream
auto music = rtype::engine::component::music_stream(
    "assets/music/menu_theme.ogg",
    0.7f,  // Volume
    true   // Loop
);

// Control playback
music.isPlaying = true;   // Start playing
music.loop = true;        // Enable looping
music.volume = 0.5f;      // Adjust volume

// Stop music
music.isPlaying = false;
```

**Properties:**
- `music` (Music) - Raylib music stream handle
- `musicPath` (std::string) - Path to music file
- `volume` (float) - Volume (0.0 to 1.0)
- `isLoaded` (bool) - Is music loaded
- `isPlaying` (bool) - Is currently playing
- `loop` (bool) - Loop the music

**Supported Formats:** WAV, OGG, MP3, FLAC, XM, MOD

---

### Audio Listener Component

**File:** `engine/components/include/aud_audio.hpp`

Represents the "ear" for 3D audio (typically attached to the camera/player).

```cpp
#include "aud_audio.hpp"

// Create audio listener
auto listener = rtype::engine::component::audio_listener(1.0f);

// Control master volume
listener.masterVolume = 0.8f;

// Mute all audio
listener.muted = true;

// Unmute
listener.muted = false;
```

**Properties:**
- `masterVolume` (float) - Master volume multiplier
- `muted` (bool) - Is audio muted

---

### Audio Emitter Component

**File:** `engine/components/include/aud_audio.hpp`

Provides 3D positional audio with distance-based volume attenuation.

```cpp
#include "aud_audio.hpp"

// Create 3D audio emitter
auto emitter = rtype::engine::component::audio_emitter(
    100.0f, 200.0f, 0.0f  // X, Y, Z position
);

// Configure 3D audio
emitter.maxDistance = 300.0f;  // Max hearing distance
emitter.rolloff = 1.0f;        // Volume falloff rate (higher = faster falloff)
emitter.is3D = true;           // Enable 3D positioning

// Update position (typically from transform)
emitter.x = entity.position.x;
emitter.y = entity.position.y;
emitter.z = 0.0f;
```

**Properties:**
- `x`, `y`, `z` (float) - 3D position
- `maxDistance` (float) - Maximum hearing distance
- `rolloff` (float) - Volume falloff rate (1.0 = linear)
- `is3D` (bool) - Use 3D positioning

**Volume Calculation:**
```
distance = sqrt((emitterX - listenerX)² + (emitterY - listenerY)² + (emitterZ - listenerZ)²)
if distance > maxDistance: volume = 0
else: volume = (1 - distance/maxDistance)^rolloff
```

---

### Audio Trigger Component

**File:** `engine/components/include/aud_audio.hpp`

Triggers audio playback on specific events.

```cpp
#include "aud_audio.hpp"

using TriggerType = rtype::engine::component::audio_trigger::TriggerType;

// Create trigger
auto trigger = rtype::engine::component::audio_trigger(TriggerType::ON_COLLISION);

// Configure trigger
trigger.oneShot = true;  // Only trigger once
trigger.triggered = false;

// Trigger audio manually
trigger.triggered = true;  // Will play on next audio_trigger_system update
```

**Trigger Types:**
- `ON_COLLISION` - Play on collision
- `ON_SPAWN` - Play when entity spawns
- `ON_DESTROY` - Play when entity is destroyed
- `ON_BUTTON_CLICK` - Play on UI button click
- `ON_HOVER` - Play on mouse hover
- `MANUAL` - Trigger manually via code

**Properties:**
- `triggerType` (TriggerType) - When to trigger
- `triggered` (bool) - Has been triggered
- `oneShot` (bool) - Only trigger once

---

### Audio Mixer Component

**File:** `engine/components/include/aud_audio.hpp`

Controls volume levels for different audio categories.

```cpp
#include "aud_audio.hpp"

// Create mixer (typically one per game)
auto mixer = rtype::engine::component::audio_mixer();

// Set category volumes
mixer.masterVolume = 1.0f;   // Master (affects all)
mixer.musicVolume = 0.7f;    // Background music
mixer.sfxVolume = 0.8f;      // Sound effects
mixer.voiceVolume = 1.0f;    // Voice/dialogue
mixer.ambientVolume = 0.5f;  // Ambient sounds

// Mute categories
mixer.masterMuted = false;   // Mute everything
mixer.musicMuted = false;    // Mute music only
mixer.sfxMuted = false;      // Mute SFX only

// Example: Settings menu slider
slider.onValueChanged = [&mixer](float value) {
    mixer.musicVolume = value / 100.0f;  // Convert 0-100 to 0.0-1.0
};
```

**Properties:**
- `masterVolume` (float) - Master volume (0-1)
- `musicVolume` (float) - Music category volume (0-1)
- `sfxVolume` (float) - SFX category volume (0-1)
- `voiceVolume` (float) - Voice category volume (0-1)
- `ambientVolume` (float) - Ambient category volume (0-1)
- `masterMuted` (bool) - Master mute
- `musicMuted` (bool) - Music mute
- `sfxMuted` (bool) - SFX mute

**Final Volume Calculation:**
```
finalVolume = sourceVolume × categoryVolume × masterVolume
if (muted) finalVolume = 0
```

---

### Audio Category Component

**File:** `engine/components/include/aud_audio.hpp`

Tags audio sources by category for mixer control.

```cpp
#include "aud_audio.hpp"

using Category = rtype::engine::component::audio_category::Category;

// Tag as SFX
auto sfxCategory = rtype::engine::component::audio_category(Category::SFX);

// Tag as music
auto musicCategory = rtype::engine::component::audio_category(Category::MUSIC);

// Tag as UI sound
auto uiCategory = rtype::engine::component::audio_category(Category::UI);
```

**Categories:**
- `MASTER` - Master category
- `MUSIC` - Background music
- `SFX` - Sound effects
- `VOICE` - Voice/dialogue
- `AMBIENT` - Ambient sounds
- `UI` - User interface sounds

---

### Audio Pool Component

**File:** `engine/components/include/aud_audio.hpp`

Manages multiple sound instances to prevent audio clipping.

```cpp
#include "aud_audio.hpp"

// Create audio pool
auto pool = rtype::engine::component::audio_pool(
    4,      // Max concurrent plays
    0.05f   // Min interval between plays (seconds)
);

// The system will automatically:
// - Limit concurrent plays to maxConcurrent
// - Enforce minimum interval between plays
// - Track currently playing count
```

**Properties:**
- `maxConcurrent` (int) - Max simultaneous plays
- `currentPlaying` (int) - Current playing count (read-only)
- `minInterval` (float) - Minimum time between plays (seconds)
- `lastPlayTime` (float) - Last play timestamp (read-only)

**Use Cases:**
- Rapid-fire weapons (prevent audio spam)
- Footsteps (limit overlap)
- Collision sounds (prevent clipping)

---

### Audio Fade Component

**File:** `engine/components/include/aud_audio.hpp`

Smooth volume transitions for fade in/out effects.

```cpp
#include "aud_audio.hpp"

// Create fade
auto fade = rtype::engine::component::audio_fade(
    1.0f,  // Target volume
    0.5f   // Fade speed (units per second)
);

// Fade in from silence
fade.targetVolume = 1.0f;
fade.fadeSpeed = 1.0f;  // 1 second to full volume
fade.active = true;
fade.stopOnComplete = false;

// Fade out and stop
fade.targetVolume = 0.0f;
fade.fadeSpeed = 0.5f;  // 2 seconds to silence
fade.active = true;
fade.stopOnComplete = true;  // Stop audio when fade completes
```

**Properties:**
- `targetVolume` (float) - Target volume (0-1)
- `fadeSpeed` (float) - Fade rate (units per second)
- `active` (bool) - Is fading active
- `stopOnComplete` (bool) - Stop audio when fade completes

**Example Durations:**
```
fadeSpeed = 1.0 → 1 second to fade from 0 to 1
fadeSpeed = 0.5 → 2 seconds to fade from 0 to 1
fadeSpeed = 2.0 → 0.5 seconds to fade from 0 to 1
```

---

### Audio Priority Component

**File:** `engine/components/include/aud_audio.hpp`

Assigns playback priority for sound management.

```cpp
#include "aud_audio.hpp"

using Level = rtype::engine::component::audio_priority::Level;

// Low priority (background sounds)
auto lowPriority = rtype::engine::component::audio_priority(Level::LOW);

// Normal priority (regular gameplay)
auto normalPriority = rtype::engine::component::audio_priority(Level::NORMAL);

// High priority (important events)
auto highPriority = rtype::engine::component::audio_priority(Level::HIGH);

// Critical priority (always play)
auto criticalPriority = rtype::engine::component::audio_priority(Level::CRITICAL);
```

**Priority Levels:**
- `LOW` (0) - Background, ambient sounds
- `NORMAL` (1) - Regular gameplay sounds
- `HIGH` (2) - Important events (power-ups, hits)
- `CRITICAL` (3) - Player death, boss sounds, cutscenes

**Usage:** When too many sounds play simultaneously, lower priority sounds are culled first.

---

### Audio Variation Component

**File:** `engine/components/include/aud_audio.hpp`

Randomizes pitch and volume for variety.

```cpp
#include "aud_audio.hpp"

// Create variation
auto variation = rtype::engine::component::audio_variation(
    0.9f, 1.1f,  // Pitch range (90% to 110%)
    0.9f, 1.1f   // Volume range (90% to 110%)
);

// Extreme variation
auto extremeVar = rtype::engine::component::audio_variation(
    0.7f, 1.3f,  // 70% to 130% pitch
    0.8f, 1.2f   // 80% to 120% volume
);

// Pitch-only variation
auto pitchVar = rtype::engine::component::audio_variation(
    0.95f, 1.05f,  // 5% pitch variation
    1.0f, 1.0f     // No volume variation
);
```

**Properties:**
- `pitchMin` (float) - Minimum pitch multiplier
- `pitchMax` (float) - Maximum pitch multiplier
- `volumeMin` (float) - Minimum volume multiplier
- `volumeMax` (float) - Maximum volume multiplier

**Use Cases:**
- Footsteps (prevent repetitive sound)
- Gunshots (more realistic)
- Explosions (add variety)
- Voice lines (subtle variation)

---

### Audio Loop Points Component

**File:** `engine/components/include/aud_audio.hpp`

Defines custom loop regions for seamless music loops (intro + loop pattern).

```cpp
#include "aud_audio.hpp"

// Create loop points
auto loopPoints = rtype::engine::component::audio_loop_points(
    5.0f,   // Loop start time (seconds)
    30.0f   // Loop end time (seconds)
);
loopPoints.useLoopPoints = true;

// Typical use case: Intro (0-5s) + Loop (5-30s)
// Music plays: 0->5->30, then jumps to 5 and repeats 5->30
```

**Properties:**
- `loopStart` (float) - Loop start time (seconds)
- `loopEnd` (float) - Loop end time (seconds)
- `useLoopPoints` (bool) - Enable custom loop points

**Common Pattern:**
```
0s -------- 5s -------- 30s
   [Intro]    [  Loop  ]
              ↑         ↓
              └─────────┘ (repeats)
```

---

## Audio Systems

Systems process audio components and handle playback logic.

### Audio Init System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Initializes the Raylib audio device.

```cpp
void audio_init_system();
```

**Purpose:** Initialize audio device and prepare for audio playback.

**Usage:** Call once at application startup, before any audio operations.

```cpp
// At game startup
audio_init_system();
```

---

### Audio Cleanup System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Unloads all audio and closes the audio device.

```cpp
void audio_cleanup_system(
    Registry& registry,
    hybrid_array<audio_source>& sources,
    hybrid_array<music_stream>& music
);
```

**Purpose:** Clean up audio resources and close audio device.

**Usage:** Call once at application shutdown.

```cpp
// At game shutdown
registry.run_system(audio_cleanup_system);
```

---

### Audio Source Load System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Loads sound files for audio_source components.

```cpp
void audio_source_load_system(
    Registry& registry,
    hybrid_array<audio_source>& sources
);
```

**Purpose:** Load sound files from disk into memory.

**Behavior:**
- Loads sounds that haven't been loaded yet
- Sets `isLoaded` flag when successful
- Applies initial volume and pitch
- Plays automatically if `autoPlay` is true
- Logs errors for failed loads

**Usage:** Call during scene loading or after creating new audio sources.

---

### Music Stream Load System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Loads music files for music_stream components.

```cpp
void music_stream_load_system(
    Registry& registry,
    hybrid_array<music_stream>& music
);
```

**Purpose:** Load music files and prepare streaming.

**Behavior:**
- Loads music streams that haven't been loaded
- Sets `isLoaded` flag when successful
- Configures looping based on `loop` flag
- Applies initial volume

---

### Audio Source Playback System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Plays sounds with mixer and category volume control.

```cpp
void audio_source_playback_system(
    Registry& registry,
    hybrid_array<audio_source>& sources,
    hybrid_array<audio_category>& categories,
    hybrid_array<audio_mixer>& mixers
);
```

**Purpose:** Apply mixer volumes and manage sound playback.

**Behavior:**
- Applies category volume (SFX, UI, etc.)
- Applies mixer volume (master, category mutes)
- Calculates final volume: `source × category × master`
- Respects mute flags

**Usage:** Call every frame.

---

### Music Stream Playback System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Updates music streams and manages playback.

```cpp
void music_stream_playback_system(
    Registry& registry,
    hybrid_array<music_stream>& music,
    hybrid_array<audio_mixer>& mixers
);
```

**Purpose:** Update music streams and apply mixer volumes.

**Behavior:**
- Calls `UpdateMusicStream` (required for streaming)
- Applies mixer volumes (music category × master)
- Starts/stops music based on `isPlaying` flag
- Respects mute flags

**Usage:** Call every frame.

---

### Audio Mixer System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Applies mixer settings to all audio.

```cpp
void audio_mixer_system(
    Registry& registry,
    hybrid_array<audio_mixer>& mixers,
    hybrid_array<audio_source>& sources,
    hybrid_array<music_stream>& music
);
```

**Purpose:** Real-time mixer updates.

**Note:** Most mixer logic is handled in playback systems. This system can be extended for advanced mixing features.

---

### Audio Trigger System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Triggers audio playback based on events.

```cpp
void audio_trigger_system(
    Registry& registry,
    hybrid_array<audio_trigger>& triggers,
    hybrid_array<audio_source>& sources
);
```

**Purpose:** Play sounds when triggers are activated.

**Behavior:**
- Checks if trigger is activated (`triggered` flag)
- Plays associated audio source
- Respects `oneShot` flag (only trigger once)
- Resets `triggered` flag for repeatable triggers

**Usage:** Set `trigger.triggered = true` when event occurs.

---

### Audio 3D System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Calculates distance-based volume attenuation.

```cpp
void audio_3d_system(
    Registry& registry,
    hybrid_array<audio_emitter>& emitters,
    hybrid_array<audio_listener>& listeners,
    hybrid_array<audio_source>& sources
);
```

**Purpose:** Provide 3D positional audio with distance falloff.

**Behavior:**
- Calculates distance between emitter and listener
- Applies volume attenuation based on distance
- Uses `maxDistance` and `rolloff` for falloff curve
- Sounds beyond `maxDistance` are silent

**Formula:**
```
distance = sqrt((x2-x1)² + (y2-y1)² + (z2-z1)²)
if distance > maxDistance: volume = 0
else: volume = (1 - distance/maxDistance)^rolloff
```

---

### Audio Pool System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Manages sound pooling to prevent audio clipping.

```cpp
void audio_pool_system(
    Registry& registry,
    hybrid_array<audio_pool>& pools,
    hybrid_array<audio_source>& sources
);
```

**Purpose:** Limit concurrent sound plays and enforce intervals.

**Behavior:**
- Tracks currently playing sounds
- Prevents playing if `maxConcurrent` reached
- Enforces `minInterval` between plays
- Updates `currentPlaying` count

---

### Audio Fade System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Handles smooth volume transitions.

```cpp
void audio_fade_system(
    Registry& registry,
    hybrid_array<audio_fade>& fades,
    hybrid_array<audio_source>& sources,
    hybrid_array<music_stream>& music
);
```

**Purpose:** Fade audio in/out smoothly.

**Behavior:**
- Gradually changes volume toward target
- Uses `fadeSpeed` to determine rate
- Sets `active = false` when complete
- Optionally stops audio when fade completes (`stopOnComplete`)

**Usage:** Set `fade.active = true` to start fading.

---

### Audio Variation System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Applies random variations to sound properties.

```cpp
void audio_variation_system(
    Registry& registry,
    hybrid_array<audio_variation>& variations,
    hybrid_array<audio_source>& sources
);
```

**Purpose:** Randomize pitch and volume for variety.

**Behavior:**
- Applies random pitch within range
- Applies random volume within range
- Creates unique sound for each play

---

### Audio Loop Points System

**File:** `engine/systems/include/aud_audio_sys.hpp`

Manages custom loop regions for music.

```cpp
void audio_loop_points_system(
    Registry& registry,
    hybrid_array<audio_loop_points>& loopPoints,
    hybrid_array<music_stream>& music
);
```

**Purpose:** Handle intro + loop music patterns.

**Behavior:**
- Monitors music playback position
- Seeks to `loopStart` when `loopEnd` is reached
- Creates seamless intro + loop pattern

---

## Usage Examples

### Example 1: Basic Sound Effect

```cpp
#include "Registry.hpp"
#include "aud_audio.hpp"

// Initialize audio
audio_init_system();

// Create sound entity
auto shootSound = registry.spawn_entity();

// Add audio source
registry.addComponent(shootSound,
    rtype::engine::component::audio_source(
        "assets/sounds/shoot.wav",
        0.8f,  // Volume
        1.0f   // Pitch
    )
);

// Load the sound
registry.run_system(audio_source_load_system);

// Play when shooting
auto& sound = registry.getComponent<audio_source>(shootSound);
if (sound.isLoaded && IsKeyPressed(KEY_SPACE)) {
    PlaySound(sound.sound);
}
```

---

### Example 2: Background Music with Loop

```cpp
// Create music entity
auto bgMusic = registry.spawn_entity();

// Add music stream
auto music = rtype::engine::component::music_stream(
    "assets/music/level1.ogg",
    0.7f,   // Volume
    true    // Loop
);
music.isPlaying = true;  // Start playing immediately
registry.addComponent(bgMusic, music);

// Load and play
registry.run_system(music_stream_load_system);

// In game loop:
registry.run_system(music_stream_playback_system);  // Must call every frame!
```

---

### Example 3: Volume Mixer (Settings Menu)

```cpp
// Create mixer entity (global)
auto mixerEntity = registry.spawn_entity();
auto mixer = rtype::engine::component::audio_mixer();
registry.addComponent(mixerEntity, mixer);

// Create volume sliders in UI
auto musicSlider = createSlider({300, 200, 200, 20}, 0, 100, 70);
musicSlider.onValueChanged = [&mixer](float value) {
    mixer.musicVolume = value / 100.0f;
};

auto sfxSlider = createSlider({300, 250, 200, 20}, 0, 100, 80);
sfxSlider.onValueChanged = [&mixer](float value) {
    mixer.sfxVolume = value / 100.0f;
};

// Create mute toggle
auto muteToggle = createToggle({300, 300, 40, 20}, false);
muteToggle.onToggle = [&mixer](bool muted) {
    mixer.masterMuted = muted;
};

// Apply mixer every frame
registry.run_system(audio_source_playback_system);
registry.run_system(music_stream_playback_system);
```

---

### Example 4: 3D Positional Audio

```cpp
// Create listener (attach to player/camera)
auto listenerEntity = registry.spawn_entity();
registry.addComponent(listenerEntity,
    rtype::engine::component::audio_listener(1.0f)
);

// Create 3D sound source (enemy)
auto enemySound = registry.spawn_entity();

// Add transform (position)
registry.addComponent(enemySound,
    rtype::engine::component::transform2d({300, 200})
);

// Add audio source
registry.addComponent(enemySound,
    rtype::engine::component::audio_source("assets/sounds/enemy.wav")
);

// Add 3D emitter
auto emitter = rtype::engine::component::audio_emitter(300, 200, 0);
emitter.maxDistance = 400.0f;  // Hear up to 400 pixels away
emitter.rolloff = 1.5f;        // Faster falloff
registry.addComponent(enemySound, emitter);

// Update emitter position from transform
auto& transform = registry.getComponent<transform2d>(enemySound);
auto& emit = registry.getComponent<audio_emitter>(enemySound);
emit.x = transform.position.x;
emit.y = transform.position.y;

// Apply 3D audio every frame
registry.run_system(audio_3d_system);
```

---

### Example 5: Audio Pooling (Rapid Fire)

```cpp
// Create rapid-fire weapon sound
auto gunSound = registry.spawn_entity();

// Add audio source
registry.addComponent(gunSound,
    rtype::engine::component::audio_source("assets/sounds/gun.wav", 0.6f)
);

// Add audio pool
auto pool = rtype::engine::component::audio_pool(
    3,      // Max 3 concurrent sounds
    0.1f    // 0.1 second minimum between shots
);
registry.addComponent(gunSound, pool);

// Add category
registry.addComponent(gunSound,
    rtype::engine::component::audio_category(
        rtype::engine::component::audio_category::Category::SFX
    )
);

// In game loop:
registry.run_system(audio_pool_system);

// Fire weapon (audio pool prevents spam)
if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
    auto& sound = registry.getComponent<audio_source>(gunSound);
    PlaySound(sound.sound);  // Pool system manages this
}
```

---

### Example 6: Fade In/Out Music

```cpp
// Create music with fade
auto menuMusic = registry.spawn_entity();

auto music = rtype::engine::component::music_stream(
    "assets/music/menu.ogg", 0.0f, true  // Start at 0 volume
);
music.isPlaying = true;
registry.addComponent(menuMusic, music);

// Add fade component
auto fade = rtype::engine::component::audio_fade(
    0.7f,  // Target volume
    0.5f   // 1.4 second fade duration
);
fade.active = true;  // Start fading in
registry.addComponent(menuMusic, fade);

// Fade out when leaving menu
auto& fadeOut = registry.getComponent<audio_fade>(menuMusic);
fadeOut.targetVolume = 0.0f;
fadeOut.fadeSpeed = 1.0f;  // Faster fade out
fadeOut.stopOnComplete = true;  // Stop music when silent
fadeOut.active = true;

// In game loop:
registry.run_system(audio_fade_system);
registry.run_system(music_stream_playback_system);
```

---

### Example 7: Audio Variation (Footsteps)

```cpp
// Create footstep sound
auto footstep = registry.spawn_entity();

// Add audio source
registry.addComponent(footstep,
    rtype::engine::component::audio_source("assets/sounds/step.wav", 0.4f)
);

// Add variation for variety
auto variation = rtype::engine::component::audio_variation(
    0.85f, 1.15f,  // ±15% pitch variation
    0.9f, 1.1f     // ±10% volume variation
);
registry.addComponent(footstep, variation);

// Play footstep with variation
registry.run_system(audio_variation_system);  // Apply random variation
auto& sound = registry.getComponent<audio_source>(footstep);
PlaySound(sound.sound);  // Sounds slightly different each time
```

---

### Example 8: Complete Audio Loop

```cpp
void AudioGameLoop(Registry& registry) {
    // Initialize audio at startup
    audio_init_system();
    
    // Load all audio
    registry.run_system(audio_source_load_system);
    registry.run_system(music_stream_load_system);
    
    while (!WindowShouldClose()) {
        
        // === UPDATE PHASE ===
        
        // Update 3D audio positions
        registry.run_system(audio_3d_system);
        
        // Handle audio triggers
        registry.run_system(audio_trigger_system);
        
        // Apply audio pooling
        registry.run_system(audio_pool_system);
        
        // Apply fade effects
        registry.run_system(audio_fade_system);
        
        // Apply audio variations (when needed)
        // registry.run_system(audio_variation_system);
        
        // Handle custom loop points
        registry.run_system(audio_loop_points_system);
        
        // Apply mixer volumes
        registry.run_system(audio_source_playback_system);
        registry.run_system(music_stream_playback_system);
        
        // === GAMEPLAY ===
        // (game logic, rendering, etc.)
        
        BeginDrawing();
        // ... render game ...
        EndDrawing();
    }
    
    // Cleanup at shutdown
    registry.run_system(audio_cleanup_system);
}
```

---

### Example 9: Event-Triggered Audio

```cpp
// Create explosion sound with trigger
auto explosion = registry.spawn_entity();

// Add audio source
registry.addComponent(explosion,
    rtype::engine::component::audio_source("assets/sounds/explosion.wav", 1.0f)
);

// Add trigger
auto trigger = rtype::engine::component::audio_trigger(
    rtype::engine::component::audio_trigger::TriggerType::ON_COLLISION
);
trigger.oneShot = false;  // Can trigger multiple times
registry.addComponent(explosion, trigger);

// In collision system:
if (collisionDetected) {
    auto& trig = registry.getComponent<audio_trigger>(explosion);
    trig.triggered = true;  // Will play on next audio_trigger_system update
}

// In game loop:
registry.run_system(audio_trigger_system);
```

---

### Example 10: Music with Intro and Loop

```cpp
// Create music with custom loop points
auto bossMusic = registry.spawn_entity();

// Add music stream
auto music = rtype::engine::component::music_stream(
    "assets/music/boss_theme.ogg", 0.8f, false  // Don't use default loop
);
music.isPlaying = true;
registry.addComponent(bossMusic, music);

// Add loop points
// Intro: 0-8 seconds, Loop: 8-45 seconds
auto loopPoints = rtype::engine::component::audio_loop_points(
    8.0f,   // Loop start (after intro)
    45.0f   // Loop end
);
loopPoints.useLoopPoints = true;
registry.addComponent(bossMusic, loopPoints);

// The music will play:
// 0s -> 8s -> 45s, then jump back to 8s and repeat 8s -> 45s

// In game loop:
registry.run_system(audio_loop_points_system);
registry.run_system(music_stream_playback_system);
```

---

## Best Practices

### 1. Audio System Order

Always process audio systems in this order:
1. **Load systems** (at startup/scene load)
2. **3D positioning** (update emitter positions)
3. **Trigger system** (event-based playback)
4. **Pool system** (prevent clipping)
5. **Fade system** (volume transitions)
6. **Variation system** (randomization)
7. **Loop points** (custom loops)
8. **Playback systems** (apply volumes and play)

### 2. Music Stream Updates

**CRITICAL:** Always call `music_stream_playback_system` every frame!

```cpp
// In game loop
registry.run_system(music_stream_playback_system);  // Required for streaming!
```

Music streams buffer audio data and need continuous updates.

### 3. Audio Loading

Load audio during scene loading, not during gameplay:

```cpp
// Good - load during scene setup
void LoadLevel() {
    createAudioEntities();
    registry.run_system(audio_source_load_system);
    registry.run_system(music_stream_load_system);
}

// Bad - loading during gameplay causes stuttering
void Update() {
    registry.run_system(audio_source_load_system);  // Don't do this!
}
```

### 4. File Format Selection

- **WAV** - Uncompressed, large files, lowest CPU usage
- **OGG** - Compressed, good quality, moderate CPU usage (recommended)
- **MP3** - Compressed, patent issues, moderate CPU usage

**Recommendation:** Use OGG for music, WAV or OGG for SFX.

### 5. Sound vs Music

- **Use Sound (audio_source)** for:
  - Short clips (< 5 seconds)
  - Effects that play frequently
  - Sounds that play simultaneously
  
- **Use Music (music_stream)** for:
  - Long clips (> 5 seconds)
  - Background music
  - Ambient loops
  - Voice dialogue

### 6. Volume Management

Keep volumes in reasonable ranges:

```cpp
// Good volume hierarchy
mixer.masterVolume = 1.0f;    // Master at 100%
mixer.musicVolume = 0.6-0.8f; // Music quieter than SFX
mixer.sfxVolume = 0.8-1.0f;   // SFX clear and present
mixer.ambientVolume = 0.3-0.5f; // Ambient subtle

// Individual sounds
explosionSound.volume = 1.0f;  // Loud
footstepSound.volume = 0.3f;   // Quiet
voiceSound.volume = 0.9f;      // Clear
```

### 7. Audio Pooling

Use audio pools for rapid-fire sounds:

```cpp
// Sounds that need pooling:
// - Gunfire
// - Footsteps
// - Collision sounds
// - Particle effects with audio

auto pool = audio_pool(
    3,      // Max 3 concurrent (adjust based on sound)
    0.05f   // 50ms minimum interval
);
```

### 8. 3D Audio Performance

Limit 3D audio calculations:

```cpp
// Update emitter positions from transform
emitter.x = transform.position.x;
emitter.y = transform.position.y;

// Use reasonable max distances
emitter.maxDistance = 500.0f;  // Not too large

// Cull distant sounds before 3D calculations
if (distanceToPlayer > emitter.maxDistance * 1.5f) {
    continue;  // Skip this sound
}
```

### 9. Memory Management

Unload unused audio:

```cpp
// When changing scenes
registry.run_system(audio_cleanup_system);

// Then reload for new scene
registry.run_system(audio_source_load_system);
```

### 10. Error Handling

Always check if audio is loaded:

```cpp
auto& sound = registry.getComponent<audio_source>(entity);
if (sound.isLoaded) {
    PlaySound(sound.sound);
} else {
    std::cerr << "Sound not loaded: " << sound.soundPath << std::endl;
}
```

---

## Common Issues & Solutions

### Issue: No sound playing

**Solution:**
- Call `audio_init_system()` at startup
- Check audio device is available
- Verify sound files exist at specified paths
- Ensure volume is not 0 or muted
- Check `isLoaded` flag is true

### Issue: Music not playing

**Solution:**
- Call `music_stream_playback_system()` every frame
- Set `music.isPlaying = true`
- Check music file exists and is valid format
- Verify mixer is not muted

### Issue: Audio stuttering

**Solution:**
- Don't load audio during gameplay
- Reduce concurrent sounds with audio pools
- Use compressed formats (OGG) for long clips
- Check CPU usage

### Issue: Sounds overlapping/clipping

**Solution:**
```cpp
// Use audio pools
auto pool = audio_pool(2, 0.1f);  // Max 2, 0.1s interval
registry.addComponent(entity, pool);
```

### Issue: 3D audio not working

**Solution:**
- Ensure `emitter.is3D = true`
- Update emitter position each frame
- Check `maxDistance` is reasonable
- Verify listener exists
- Run `audio_3d_system` before playback systems

### Issue: Fade not working

**Solution:**
```cpp
// Activate fade
fade.active = true;

// Ensure fade system runs
registry.run_system(audio_fade_system);

// Check fade speed is reasonable
fade.fadeSpeed = 1.0f;  // Not too slow
```

### Issue: Music loop has gap

**Solution:**
- Ensure audio file loops seamlessly
- Use custom loop points to skip intro
- Check music format supports seeking (OGG, MP3)

---

## Audio File Organization

Recommended folder structure:

```
assets/
  sounds/         # Sound effects
    player/
      shoot.wav
      jump.wav
    enemies/
      hit.wav
      death.wav
    ui/
      click.wav
      hover.wav
  music/          # Background music
    menu.ogg
    level1.ogg
    boss.ogg
  ambient/        # Ambient loops
    wind.ogg
    rain.ogg
```

---

## Additional Resources

- **Graphics System** - See `Graphics_System.md`
- **Input System** - See `Input_System.md`
- **UI System** - See `UI_System.md`
- **ECS Registry** - See `engine.md`
- **Raylib Audio** - [raylib.com/cheatsheet](https://www.raylib.com/cheatsheet/cheatsheet.html)

---

**End of Audio System Documentation**
