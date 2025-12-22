# Input System Documentation

## Table of Contents
1. [Overview](#overview)
2. [Core Concepts](#core-concepts)
3. [Input Components](#input-components)
4. [Input Systems](#input-systems)
5. [Usage Examples](#usage-examples)
6. [Best Practices](#best-practices)

---

## Overview

The R-Type engine features a sophisticated input system built on the Entity-Component-System (ECS) architecture. It provides flexible, rebindable controls with support for multiple input devices, combo systems, input buffering, and network-ready input handling.

### Key Features
- **Multi-device support** - Keyboard, mouse, gamepad, and touch input
- **Rebindable controls** - Per-entity custom key mappings
- **Input buffering** - For combo systems and special moves
- **Action state management** - Cooldowns, durations, and state tracking
- **Input history** - For replay systems and rollback netcode
- **Edge detection** - Pressed, just pressed, and just released states
- **Pointer tracking** - Mouse/touch with hover and drag support
- **Network-ready** - Bitfield-based input for efficient serialization

---

## Core Concepts

### Input Processing Pipeline

The input system processes inputs in several stages:

1. **Polling Stage** - Read raw inputs from hardware (keyboard, mouse, gamepad)
2. **Mapping Stage** - Convert physical keys to logical actions using bindings
3. **State Stage** - Store current and previous frame states for edge detection
4. **Processing Stage** - Convert inputs to game actions (movement, attacks, etc.)
5. **Buffering Stage** - Store inputs for combo detection and input buffering

### Input Layers

The system separates inputs into different abstraction levels:

- **Raw Input** - Physical keys/buttons (KEY_SPACE, MOUSE_LEFT)
- **Logical Input** - Abstract actions (UP, DOWN, ACTION_A)
- **Game Actions** - High-level gameplay (JUMP, ATTACK, DASH)

This separation allows for:
- Easy rebinding without changing game logic
- Multiple control schemes
- Network input synchronization
- Input replay and prediction

---

## Input Components

### Input State Component

**File:** `engine/components/include/inp_input_state.hpp`

The core component that stores current frame input state using efficient bitflags.

```cpp
#include "inp_input_state.hpp"

// Create input state
auto input = rtype::engine::component::input_state();

// Check if input is pressed
if (input.isPressed(rtype::engine::component::input_state::UP)) {
    // Move up
}

// Check if just pressed this frame
if (input.isJustPressed(rtype::engine::component::input_state::ACTION_A)) {
    // Fire weapon
}

// Check if just released
if (input.isJustReleased(rtype::engine::component::input_state::ACTION_B)) {
    // End dash
}

// Set input programmatically (for AI or network)
input.setInput(rtype::engine::component::input_state::LEFT, true);

// Update for next frame (stores current as previous)
input.update();
```

**Input Flags:**
- `UP`, `DOWN`, `LEFT`, `RIGHT` - Directional inputs
- `ACTION_A` - Primary action (shoot/jump) - Space key
- `ACTION_B` - Secondary action (dash/special) - Shift key
- `ACTION_X` - Tertiary action - E key
- `ACTION_Y` - Quaternary action - Q key
- `START` - Pause/menu - Enter key
- `SELECT` - Select/back - Escape key
- `L_BUMPER`, `R_BUMPER` - Left/right bumpers - 1/2 keys
- `L_TRIGGER`, `R_TRIGGER` - Left/right triggers - 3/4 keys

**Methods:**
- `isPressed(mask)` - Check if input is currently held
- `isJustPressed(mask)` - Check if input was pressed this frame
- `isJustReleased(mask)` - Check if input was released this frame
- `setInput(mask, value)` - Set input flag
- `update()` - Store current state as previous (call each frame)
- `clear()` - Clear all inputs

**Properties:**
- `flags` (uint16_t) - Current frame input bitfield
- `prev_flags` (uint16_t) - Previous frame input bitfield

---

### Input Mapping Component

**File:** `engine/components/include/inp_input_mapping.hpp`

Allows per-entity rebindable controls and custom key bindings.

```cpp
#include "inp_input_mapping.hpp"

auto mapping = rtype::engine::component::input_mapping();

// Add keyboard bindings
mapping.addBinding(
    rtype::engine::component::input_device::KEYBOARD,
    KEY_W,  // Physical key
    rtype::engine::component::input_state::UP  // Logical action
);

mapping.addBinding(
    rtype::engine::component::input_device::KEYBOARD,
    KEY_SPACE,
    rtype::engine::component::input_state::ACTION_A
);

// Add gamepad bindings
mapping.gamepad_id = 0;  // Player 1 gamepad
mapping.addBinding(
    rtype::engine::component::input_device::GAMEPAD,
    GAMEPAD_BUTTON_RIGHT_FACE_DOWN,  // A button
    rtype::engine::component::input_state::ACTION_A
);

// Set analog deadzone
mapping.analog_deadzone = 0.2f;

// Remove a binding
mapping.removeBinding(
    rtype::engine::component::input_device::KEYBOARD,
    KEY_W
);

// Clear all bindings
mapping.clearBindings();
```

**Device Types:**
- `KEYBOARD` - Keyboard keys
- `MOUSE` - Mouse buttons
- `GAMEPAD` - Gamepad/controller buttons
- `TOUCH` - Touch input (mobile)

**Properties:**
- `bindings` - Array of key bindings (max 32)
- `binding_count` - Number of active bindings
- `analog_deadzone` - Deadzone for analog sticks (0.0-1.0)
- `gamepad_id` - Which gamepad to read from (0-3)

**Methods:**
- `addBinding(device, key_code, action_mask)` - Add or update a binding
- `removeBinding(device, key_code)` - Remove a binding
- `clearBindings()` - Clear all bindings
- `getAction(device, key_code)` - Get action for a key

---

### Action State Component

**File:** `engine/components/include/inp_action_state.hpp`

High-level action management with cooldowns, durations, and state tracking.

```cpp
#include "inp_action_state.hpp"

auto actionState = rtype::engine::component::action_state();

// Set cooldowns for actions
actionState.setCooldown(rtype::engine::component::action_id::ATTACK_PRIMARY, 0.5f);  // 0.5s cooldown
actionState.setCooldown(rtype::engine::component::action_id::DASH, 1.0f);  // 1s cooldown

// Try to activate an action
if (actionState.tryActivate(rtype::engine::component::action_id::ATTACK_PRIMARY)) {
    // Action activated! Spawn bullet
}

// Check if action is ready
if (actionState.isReady(rtype::engine::component::action_id::DASH)) {
    // Dash is off cooldown
}

// Check if action is currently active
if (actionState.isActive(rtype::engine::component::action_id::BLOCK)) {
    // Player is blocking
}

// Manually deactivate an action
actionState.deactivate(rtype::engine::component::action_id::BLOCK);

// Update all actions (reduces cooldowns)
float deltaTime = GetFrameTime();
actionState.updateAll(deltaTime);
```

**Action IDs:**
- `MOVE` - Movement action
- `JUMP` - Jump action
- `DASH` - Dash/dodge action
- `ATTACK_PRIMARY` - Primary attack (shoot)
- `ATTACK_SECONDARY` - Secondary attack
- `SPECIAL_1`, `SPECIAL_2` - Special moves
- `INTERACT` - Interact with objects
- `RELOAD` - Reload weapon
- `CROUCH` - Crouch/duck
- `BLOCK` - Block/shield
- `CUSTOM_1` to `CUSTOM_5` - Custom actions

**Methods:**
- `tryActivate(action_id)` - Try to activate action (returns false if on cooldown)
- `deactivate(action_id)` - Deactivate action and start cooldown
- `isReady(action_id)` - Check if action is off cooldown
- `isActive(action_id)` - Check if action is currently active
- `setCooldown(action_id, duration)` - Set cooldown duration
- `getAction(action_id)` - Get raw action struct
- `updateAll(delta_time)` - Update all cooldowns/durations

**Action Properties:**
- `is_active` - Is the action currently active
- `cooldown_remaining` - Time until action can be used again
- `cooldown_duration` - Total cooldown duration
- `use_count` - Number of times action has been used
- `duration` - How long action has been active
- `can_cancel` - Can this action be cancelled

---

### Pointer Input Component

**File:** `engine/components/include/inp_pointer_input.hpp`

Mouse and touch input tracking with hover and drag support.

```cpp
#include "inp_pointer_input.hpp"

auto pointer = rtype::engine::component::pointer_input();

// Check position
float mouseX = pointer.x;
float mouseY = pointer.y;

// Check movement
float deltaX = pointer.delta_x;
float deltaY = pointer.delta_y;

// Check mouse buttons
if (pointer.isButtonPressed(rtype::engine::component::pointer_input::LEFT_BUTTON)) {
    // Left mouse button is held
}

if (pointer.isButtonJustPressed(rtype::engine::component::pointer_input::LEFT_BUTTON)) {
    // Left mouse button was just clicked
}

// Check hover state
if (pointer.is_hovering) {
    // Mouse is over this entity
}

if (pointer.justStartedHovering()) {
    // Mouse just entered entity bounds
}

// Check drag state
if (pointer.is_dragging) {
    float dragOffsetX = pointer.x - pointer.drag_start_x;
    float dragOffsetY = pointer.y - pointer.drag_start_y;
}

// Mouse wheel
if (pointer.wheel_delta > 0) {
    // Scrolled up
}

// Update for next frame
pointer.update();
```

**Button Masks:**
- `LEFT_BUTTON` - Left mouse button
- `RIGHT_BUTTON` - Right mouse button
- `MIDDLE_BUTTON` - Middle mouse button

**Properties:**
- `x`, `y` - Current pointer position
- `prev_x`, `prev_y` - Previous frame position
- `delta_x`, `delta_y` - Movement this frame
- `wheel_delta` - Mouse wheel delta
- `button_flags` - Button state bitfield
- `prev_button_flags` - Previous button state
- `is_hovering` - Is pointer over entity
- `was_hovering` - Was hovering last frame
- `drag_start_x`, `drag_start_y` - Drag start position
- `is_dragging` - Is currently dragging

**Methods:**
- `isButtonPressed(mask)` - Check if button is held
- `isButtonJustPressed(mask)` - Check if button just pressed
- `isButtonJustReleased(mask)` - Check if button just released
- `justStartedHovering()` - Check if hover just started
- `justStoppedHovering()` - Check if hover just ended
- `update()` - Update for next frame

---

### Input Buffer Component

**File:** `engine/components/include/inp_input_buffer.hpp`

Buffers recent inputs for combo systems and special move detection.

```cpp
#include "inp_input_buffer.hpp"

auto buffer = rtype::engine::component::input_buffer();
buffer.buffer_window = 0.3f;  // Keep inputs for 0.3 seconds

// Add input to buffer (done automatically by buffering_system)
buffer.addInput(rtype::engine::component::input_state::ACTION_A, gameTime);

// Check if input exists in buffer
if (buffer.hasInput(rtype::engine::component::input_state::ACTION_A)) {
    // ACTION_A was pressed recently
}

// Check for sequence (combo)
uint16_t combo[] = {
    rtype::engine::component::input_state::DOWN,
    rtype::engine::component::input_state::RIGHT,
    rtype::engine::component::input_state::ACTION_A
};
if (buffer.hasSequence(combo, 3)) {
    // Player performed: Down, Right, A (Hadouken!)
}

// Consume an input (prevent re-use)
buffer.consumeInput(rtype::engine::component::input_state::ACTION_A);

// Update (expire old inputs)
buffer.update(gameTime);

// Clear buffer
buffer.clear();
```

**Properties:**
- `buffer` - Circular buffer of inputs (max 16)
- `write_index` - Current write position
- `count` - Number of valid entries
- `buffer_window` - How long inputs remain valid (seconds)
- `current_time` - Current game time

**Methods:**
- `addInput(input_mask, time)` - Add input to buffer
- `update(time)` - Expire old inputs
- `hasInput(input_mask)` - Check if input exists
- `hasSequence(sequence[], length)` - Check for combo sequence
- `consumeInput(input_mask)` - Mark input as consumed
- `clear()` - Clear all inputs

---

### Input History Component

**File:** `engine/components/include/inp_input_history.hpp`

Maintains a circular buffer of past inputs for replay systems and rollback netcode.

```cpp
#include "inp_input_history.hpp"

auto history = rtype::engine::component::input_history();

// Add snapshot to history (done automatically)
history.addSnapshot(input.flags, gameTime);

// Get input from N frames ago
const auto* snapshot = history.getSnapshot(5);  // 5 frames ago
if (snapshot) {
    uint16_t oldInput = snapshot->flags;
    uint32_t oldFrame = snapshot->frame_number;
}

// Get most recent snapshot
const auto* latest = history.getLatest();

// Clear history
history.clear();
```

**Properties:**
- `history` - Circular buffer of snapshots (max 128)
- `write_index` - Current write position
- `count` - Number of valid entries
- `current_frame` - Current frame number

**Methods:**
- `addSnapshot(flags, timestamp, analog_x, analog_y)` - Add input snapshot
- `getSnapshot(frames_ago)` - Get snapshot N frames back
- `getLatest()` - Get most recent snapshot
- `clear()` - Clear history

**Snapshot Data:**
- `flags` - Input flags at that time
- `frame_number` - Frame when recorded
- `timestamp` - Game time when recorded
- `analog_x`, `analog_y` - Analog stick values

---

### Controllable Component

**File:** `engine/components/include/utl_controllable.hpp`

Simple utility component that marks an entity as player-controllable and defines movement speed.

```cpp
#include "utl_controllable.hpp"

auto controllable = rtype::engine::component::controllable();
controllable.speed = 300.0f;  // Pixels per second
```

**Properties:**
- `speed` (float) - Movement speed in pixels/second (default: 200.0)

---

## Input Systems

Systems process input components and handle the actual input logic.

### Input Polling System

**File:** `engine/systems/include/inp_input_polling.hpp`

Reads raw input from hardware and updates `input_state` components.

```cpp
void input_polling_system(
    Registry &registry,
    hybrid_array<input_state>& input_states,
    hybrid_array<input_mapping>& mappings
);
```

**Purpose:** Polls keyboard, gamepad, and mouse and updates input state.

**Behavior:**
- Reads Raylib input functions (IsKeyDown, IsGamepadButtonDown, etc.)
- If entity has `input_mapping`, uses custom bindings
- Otherwise, uses default keyboard controls
- Handles analog stick input with deadzone
- Updates previous frame state

**Default Controls:**
- Arrow keys or WASD - Directional movement
- Space - ACTION_A (primary)
- Shift - ACTION_B (secondary)
- E - ACTION_X
- Q - ACTION_Y
- Enter - START (pause)
- Escape - SELECT (back)
- 1/2 - L_BUMPER/R_BUMPER
- 3/4 - L_TRIGGER/R_TRIGGER

**Usage:** Call every frame before processing input.

---

### Pointer Polling System

**File:** `engine/systems/include/inp_input_polling.hpp`

Updates `pointer_input` components from mouse/touch.

```cpp
void pointer_polling_system(
    Registry &registry,
    hybrid_array<pointer_input>& pointer_inputs
);
```

**Purpose:** Reads mouse position, buttons, and wheel.

**Behavior:**
- Gets mouse position from Raylib
- Updates button states
- Calculates delta movement
- Reads mouse wheel
- Updates drag state

---

### Input to Movement System

**File:** `engine/systems/include/inp_input_processing.hpp`

Converts directional input into velocity for movement.

```cpp
void input_to_movement_system(
    Registry &registry,
    hybrid_array<input_state>& input_states,
    hybrid_array<velocity>& velocities,
    hybrid_array<controllable>& controllables
);
```

**Purpose:** Translates input directions to entity velocity.

**Behavior:**
- Reads UP/DOWN/LEFT/RIGHT from `input_state`
- Normalizes diagonal movement (prevents faster diagonal speed)
- Applies speed from `controllable` component
- Sets `velocity` component

**Usage:** Call after input polling, before physics update.

---

### Input to Action System

**File:** `engine/systems/include/inp_input_processing.hpp`

Maps input buttons to high-level game actions with cooldown management.

```cpp
void input_to_action_system(
    Registry &registry,
    hybrid_array<input_state>& input_states,
    hybrid_array<action_state>& action_states,
    float delta_time
);
```

**Purpose:** Converts input buttons to game actions with cooldowns.

**Behavior:**
- Updates all action cooldowns
- Maps ACTION_A to ATTACK_PRIMARY
- Maps ACTION_B to DASH
- Maps ACTION_X to SPECIAL_1
- Maps ACTION_Y to SPECIAL_2
- Handles held actions (BLOCK)
- Auto-deactivates single-frame actions
- Respects cooldowns

**Input Mapping:**
- `ACTION_A` (just pressed) → `ATTACK_PRIMARY`
- `ACTION_B` (just pressed) → `DASH`
- `ACTION_X` (just pressed) → `SPECIAL_1`, `INTERACT`
- `ACTION_Y` (just pressed) → `SPECIAL_2`
- `L_TRIGGER` (held) → `BLOCK`
- `R_BUMPER` (just pressed) → `RELOAD`

---

### Input Buffering System

**File:** `engine/systems/include/inp_input_processing.hpp`

Buffers inputs for combo detection and input buffering.

```cpp
void input_buffering_system(
    Registry &registry,
    hybrid_array<input_state>& input_states,
    hybrid_array<input_buffer>& input_buffers,
    float game_time
);
```

**Purpose:** Stores recent inputs in a buffer for combo systems.

**Behavior:**
- Adds newly pressed inputs to buffer
- Expires old inputs outside buffer window
- Buffers both action buttons and directions
- Maintains circular buffer of recent inputs

**Usage:** Call after input polling for combo-based games.

---

## Usage Examples

### Example 1: Basic Player Input

```cpp
#include "Registry.hpp"
#include "inp_input_state.hpp"
#include "utl_controllable.hpp"
#include "sim_velocity.hpp"
#include "graph_transform.hpp"

// Create player entity
auto player = registry.spawn_entity();

// Add input state
registry.addComponent(player, rtype::engine::component::input_state());

// Add controllable (for movement)
auto controllable = rtype::engine::component::controllable();
controllable.speed = 250.0f;
registry.addComponent(player, controllable);

// Add velocity
registry.addComponent(player, rtype::engine::component::velocity());

// Add transform
registry.addComponent(player, rtype::engine::component::transform2d({100.0f, 100.0f}));

// In game loop:
// 1. Poll input
registry.run_system(input_polling_system);

// 2. Convert to movement
registry.run_system(input_to_movement_system);

// 3. Apply physics (elsewhere)
```

---

### Example 2: Custom Key Bindings

```cpp
auto player = registry.spawn_entity();

// Add input state
registry.addComponent(player, rtype::engine::component::input_state());

// Create custom mapping
auto mapping = rtype::engine::component::input_mapping();

// Vim-style movement (HJKL)
mapping.addBinding(input_device::KEYBOARD, KEY_H, input_state::LEFT);
mapping.addBinding(input_device::KEYBOARD, KEY_J, input_state::DOWN);
mapping.addBinding(input_device::KEYBOARD, KEY_K, input_state::UP);
mapping.addBinding(input_device::KEYBOARD, KEY_L, input_state::RIGHT);

// Custom action keys
mapping.addBinding(input_device::KEYBOARD, KEY_F, input_state::ACTION_A);
mapping.addBinding(input_device::KEYBOARD, KEY_G, input_state::ACTION_B);

registry.addComponent(player, mapping);

// Input polling system will automatically use custom mapping
```

---

### Example 3: Action System with Cooldowns

```cpp
auto player = registry.spawn_entity();

// Add input and action state
registry.addComponent(player, rtype::engine::component::input_state());
auto actionState = rtype::engine::component::action_state();

// Set cooldowns
actionState.setCooldown(action_id::ATTACK_PRIMARY, 0.25f);  // Fire 4 times/second
actionState.setCooldown(action_id::DASH, 2.0f);             // Dash every 2 seconds
actionState.setCooldown(action_id::SPECIAL_1, 5.0f);        // Ultimate every 5 seconds

registry.addComponent(player, actionState);

// In game loop:
float deltaTime = GetFrameTime();

// Poll and process
registry.run_system(input_polling_system);
registry.run_system(input_to_action_system, deltaTime);

// Check actions in gameplay system
auto& actions = registry.getComponent<action_state>(player);
if (actions.isActive(action_id::ATTACK_PRIMARY)) {
    // Spawn bullet
}
if (actions.isActive(action_id::DASH)) {
    // Apply dash velocity boost
}
```

---

### Example 4: Combo System

```cpp
auto player = registry.spawn_entity();

// Add input state and buffer
registry.addComponent(player, rtype::engine::component::input_state());

auto buffer = rtype::engine::component::input_buffer();
buffer.buffer_window = 0.5f;  // 0.5 second window for combos
registry.addComponent(player, buffer);

// In game loop:
float gameTime = GetTime();

registry.run_system(input_polling_system);
registry.run_system(input_buffering_system, gameTime);

// Check for combos
auto& buf = registry.getComponent<input_buffer>(player);

// Hadouken: Down, Right, A
uint16_t hadouken[] = {
    input_state::DOWN,
    input_state::RIGHT,
    input_state::ACTION_A
};
if (buf.hasSequence(hadouken, 3)) {
    // Execute special move!
    buf.consumeSequence(hadouken, 3);  // Prevent re-trigger
}

// Shoryuken: Right, Down, Right, A
uint16_t shoryuken[] = {
    input_state::RIGHT,
    input_state::DOWN,
    input_state::RIGHT,
    input_state::ACTION_A
};
if (buf.hasSequence(shoryuken, 4)) {
    // Dragon punch!
    buf.consumeSequence(shoryuken, 4);
}
```

---

### Example 5: Mouse/Pointer Input

```cpp
auto cursor = registry.spawn_entity();

// Add pointer input
registry.addComponent(cursor, rtype::engine::component::pointer_input());
registry.addComponent(cursor, rtype::engine::component::transform2d());

// In game loop:
registry.run_system(pointer_polling_system);

// Use pointer input
auto& pointer = registry.getComponent<pointer_input>(cursor);
auto& transform = registry.getComponent<transform2d>(cursor);

// Update entity position to follow mouse
transform.position.x = pointer.x;
transform.position.y = pointer.y;

// Check for clicks
if (pointer.isButtonJustPressed(pointer_input::LEFT_BUTTON)) {
    // Spawn object at mouse position
}

// Check for drag
if (pointer.is_dragging) {
    float dragX = pointer.x - pointer.drag_start_x;
    float dragY = pointer.y - pointer.drag_start_y;
    // Update something based on drag
}
```

---

### Example 6: Complete Input Loop

```cpp
void GameInputLoop(Registry &registry) {
    float deltaTime = GetFrameTime();
    float gameTime = GetTime();
    
    // === INPUT PHASE ===
    
    // 1. Poll raw input from hardware
    registry.run_system(input_polling_system);
    registry.run_system(pointer_polling_system);
    
    // 2. Buffer inputs for combos
    registry.run_system(input_buffering_system, gameTime);
    
    // 3. Convert to game actions
    registry.run_system(input_to_movement_system);
    registry.run_system(input_to_action_system, deltaTime);
    
    // === GAMEPLAY PHASE ===
    // (Handle actions, spawn bullets, etc.)
    
    // === PHYSICS PHASE ===
    // (Apply velocities, check collisions)
    
    // === RENDER PHASE ===
    // (Draw everything)
}
```

---

### Example 7: Multiplayer (Split Inputs)

```cpp
// Player 1 - Keyboard
auto player1 = registry.spawn_entity();
registry.addComponent(player1, input_state());
// No mapping = default keyboard controls

// Player 2 - Gamepad
auto player2 = registry.spawn_entity();
registry.addComponent(player2, input_state());

auto p2Mapping = input_mapping();
p2Mapping.gamepad_id = 0;  // First gamepad
p2Mapping.addBinding(input_device::GAMEPAD, GAMEPAD_BUTTON_LEFT_FACE_DOWN, input_state::ACTION_A);
p2Mapping.addBinding(input_device::GAMEPAD, GAMEPAD_BUTTON_LEFT_FACE_RIGHT, input_state::ACTION_B);
registry.addComponent(player2, p2Mapping);

// Both players will receive input from different devices
registry.run_system(input_polling_system);
```

---

## Best Practices

### 1. System Order

Always process input systems in this order:
1. **Polling systems** - Read hardware input
2. **Buffering systems** - Store inputs for combos
3. **Processing systems** - Convert to actions/movement
4. **Gameplay systems** - Handle actions
5. **Physics systems** - Apply velocity

### 2. Edge Detection

Use appropriate detection methods:
- `isPressed()` - For continuous actions (holding shield, moving)
- `isJustPressed()` - For single-fire actions (shoot, jump)
- `isJustReleased()` - For charge/release mechanics

```cpp
// Wrong - fires every frame
if (input.isPressed(input_state::ACTION_A)) {
    fireWeapon();  // Fires 60 times per second!
}

// Right - fires once per press
if (input.isJustPressed(input_state::ACTION_A)) {
    fireWeapon();  // Fires once
}

// Right - continuous hold
if (input.isPressed(input_state::LEFT)) {
    moveLeft();  // Move while held
}
```

### 3. Update Input State

Always call `input.update()` at the end of each frame:

```cpp
// At end of frame
auto& input = registry.getComponent<input_state>(entity);
input.update();  // Store current as previous
```

Or let the input polling system handle it automatically.

### 4. Action Cooldowns

Always update action states each frame:

```cpp
float deltaTime = GetFrameTime();
auto& actions = registry.getComponent<action_state>(entity);
actions.updateAll(deltaTime);  // Reduce cooldowns
```

### 5. Input Mapping Best Practices

- Always provide default controls (no mapping component)
- Allow players to customize bindings
- Test with multiple input devices
- Support simultaneous keyboard + gamepad

```cpp
// Check if entity has custom mapping
if (registry.hasComponent<input_mapping>(entity)) {
    // Uses custom controls
} else {
    // Uses defaults
}
```

### 6. Network Considerations

For networked games:
- Use `input_state` flags for efficient serialization (only 2 bytes)
- Send input deltas, not full state
- Use `input_history` for client-side prediction and rollback
- Validate inputs server-side

```cpp
// Serialize input for network (2 bytes)
uint16_t inputFlags = input.flags;
// Send over network...

// Deserialize on other side
input.flags = receivedFlags;
```

### 7. Combo System Tips

- Keep `buffer_window` short (0.2-0.5 seconds)
- Clear buffer on successful combo to prevent double-triggers
- Test combos for conflicts (avoid overlapping sequences)
- Consider directional inputs + button combos

```cpp
// Good combo design
// Simple: A, A, A (triple tap)
// Complex: Down, Right, A (fighting game style)

// Bad combo design
// A, B (conflicts with normal A and B presses)
```

### 8. Deadzone Configuration

Configure gamepad deadzones appropriately:

```cpp
auto mapping = input_mapping();
mapping.analog_deadzone = 0.15f;  // 15% deadzone (good default)
// Too low: stick drift issues
// Too high: unresponsive controls
```

### 9. Mouse/Touch Boundaries

Always check if pointer is within valid bounds:

```cpp
if (pointer.is_hovering && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
    // Only respond if mouse is over entity
}
```

### 10. Action State Management

Clear or reset actions when appropriate:

```cpp
// On player death
auto& actions = registry.getComponent<action_state>(player);
for (int i = 0; i < action_state::MAX_ACTIONS; ++i) {
    actions.actions[i].deactivate();
    actions.actions[i].cooldown_remaining = 0.0f;
}

// On scene change
input.clear();
```

---

## Advanced Features

### Input Recording and Replay

```cpp
auto history = input_history();

// Record input each frame
history.addSnapshot(input.flags, gameTime);

// Playback later
const auto* snapshot = history.getSnapshot(frameOffset);
input.flags = snapshot->flags;
```

### AI Input Injection

```cpp
// AI can set input state directly
auto& aiInput = registry.getComponent<input_state>(aiEntity);

if (playerX < aiX) {
    aiInput.setInput(input_state::LEFT, true);
} else {
    aiInput.setInput(input_state::RIGHT, true);
}

if (canShoot) {
    aiInput.setInput(input_state::ACTION_A, true);
}
```

### Input Prediction (Networking)

```cpp
// Client predicts local input
input_history localHistory;
localHistory.addSnapshot(localInput.flags, frame);

// Server sends authoritative state
// Client reconciles if mismatch
const auto* predicted = localHistory.getSnapshot(serverFrame);
if (predicted->flags != serverInput) {
    // Rollback and replay
}
```

---

## Common Issues & Solutions

### Issue: Input not responding

**Solution:**
- Ensure `input_polling_system` is called every frame
- Check entity has `input_state` component
- Verify Raylib window has focus
- Check for input blocking (UI overlay)

### Issue: Actions firing every frame

**Solution:**
- Use `isJustPressed()` instead of `isPressed()`
- Implement cooldowns with `action_state`
- Check action state before executing

### Issue: Diagonal movement too fast

**Solution:**
- `input_to_movement_system` normalizes diagonals automatically
- If implementing custom movement, normalize the vector:

```cpp
float magnitude = sqrtf(x*x + y*y);
if (magnitude > 0) {
    x /= magnitude;
    y /= magnitude;
}
```

### Issue: Gamepad not detected

**Solution:**
- Check gamepad is connected before game starts
- Use `IsGamepadAvailable(gamepad_id)` to verify
- Set correct `gamepad_id` in `input_mapping`

### Issue: Combo not triggering

**Solution:**
- Increase `buffer_window` duration
- Check sequence order matches input order
- Verify inputs are being buffered (debug print buffer)
- Ensure sequence hasn't been consumed already

---

## Additional Resources

- **ECS Registry Documentation** - See `engine.md`
- **Component Registration** - See `Components_registering.md`
- **Graphics System** - See `Graphics_System.md`
- **Physics Components** - See physics documentation
- **Raylib Input Functions** - [raylib.com/cheatsheet](https://www.raylib.com/cheatsheet/cheatsheet.html)

---

**End of Input System Documentation**
