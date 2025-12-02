# UI Input Control Systems Documentation

## Overview

These systems provide comprehensive input handling for UI menus, including keyboard navigation, hotkeys, input context management, and cursor control.

## Components

### ui_focus
Marks which UI element has keyboard/gamepad focus for navigation.

**Fields:**
- `hasFocus`: Does this element currently have focus
- `tabIndex`: Tab order (lower numbers = earlier in sequence)
- `canReceiveFocus`: Can this element be focused

**Usage:**
```cpp
registry.addComponent(button, COMPONENT::ui_focus{true, 0}); // First focused element
```

### input_context
Controls which input systems are active (game vs UI).

**Contexts:**
- `GAMEPLAY`: Normal game controls active
- `UI_MENU`: Menu navigation active, game controls disabled
- `UI_TEXT_INPUT`: Text input active
- `PAUSED`: Game paused, limited controls
- `CUTSCENE`: Cutscene playing, skip only

**Fields:**
- `currentContext`: Current input context
- `previousContext`: Previous context for restoration
- `blockGameInput`: Block game controls
- `blockUIInput`: Block UI controls

**Usage:**
```cpp
auto& ctx = registry.addComponent(entity, COMPONENT::input_context{
    COMPONENT::input_context::Context::UI_MENU
});
```

### hotkey
Keyboard shortcut for actions with modifier support.

**Fields:**
- `key`: Key code (KEY_F1, KEY_ESCAPE, etc.)
- `requireCtrl`: Requires CTRL modifier
- `requireShift`: Requires SHIFT modifier
- `requireAlt`: Requires ALT modifier
- `onPressed`: Callback when pressed
- `enabled`: Is hotkey enabled

**Usage:**
```cpp
auto& hotkey = registry.addComponent(entity, COMPONENT::hotkey{KEY_S});
hotkey.requireCtrl = true;
hotkey.onPressed = []() {
    std::cout << "Ctrl+S - Save!" << std::endl;
};
```

### ui_cursor
Custom cursor state for UI interaction.

**Cursor Types:**
- `DEFAULT`: Normal arrow
- `POINTER`: Hand pointer for clickable elements
- `TEXT`: I-beam for text input
- `CROSSHAIR`: Crosshair for aiming
- `RESIZE`: Resize arrows
- `WAIT`: Loading/wait
- `DISABLED`: Not allowed

**Usage:**
```cpp
registry.addComponent(entity, COMPONENT::ui_cursor{});
```

### ui_navigation
Tracks navigation state through UI elements (for gamepad).

**Fields:**
- `currentFocusIndex`: Currently focused element index
- `totalFocusableElements`: Total number of focusable elements
- `wrapAround`: Wrap to start/end when navigating
- `navigationCooldown`: Cooldown between navigation inputs

## Systems

### ui_focus_navigation_system
Handles keyboard navigation through UI elements.

**Controls:**
- `TAB`: Next element
- `SHIFT+TAB`: Previous element
- `Arrow Keys`: Navigate up/down/left/right
- `ENTER` or `SPACE`: Activate focused element

**Features:**
- Automatic tab order sorting
- Visual focus indicators
- Wrap-around navigation

### input_context_system
Manages input contexts and blocks/unblocks input based on state.

**Behavior:**
- `GAMEPLAY`: Game input enabled, UI input blocked
- `UI_MENU`: UI input enabled, game input blocked
- `PAUSED`: Game input blocked, UI input enabled
- `CUTSCENE`: All input blocked except skip

### hotkey_system
Processes global hotkeys and triggers callbacks.

**Features:**
- Modifier key support (Ctrl, Shift, Alt)
- Enable/disable individual hotkeys
- Global hotkey processing

**Common Hotkeys:**
- `F1`: Help
- `ESC`: Back/Cancel
- `Ctrl+S`: Save
- `Ctrl+Q`: Quit
- `F11`: Fullscreen toggle

### ui_cursor_system
Updates cursor appearance based on UI element hover.

**Features:**
- Automatic cursor type switching
- Hover detection
- Raylib cursor integration

### gamepad_ui_navigation_system
Handles D-pad/analog stick navigation through UI.

**Controls:**
- `D-Pad Up/Down`: Navigate
- `A Button`: Confirm/Activate
- `B Button`: Back/Cancel
- `Start`: Pause/Menu

**Features:**
- Navigation cooldown to prevent rapid scrolling
- Wrap-around support
- Analog stick support

### input_blocker_system
Blocks game input when UI is active and vice versa.

**Features:**
- Prevents accidental game actions in menus
- Disables controllable components when blocked
- Context-aware blocking

## Complete Example

```cpp
// Setup
rtype::engine::Registry registry;

// Register components
registry.registerComponent<COMPONENT::ui_button>();
registry.registerComponent<COMPONENT::ui_focus>();
registry.registerComponent<COMPONENT::input_context>();
registry.registerComponent<COMPONENT::hotkey>();
registry.registerComponent<COMPONENT::ui_cursor>();

// Register systems
registry.addSystem<COMPONENT::ui_button>(SYSTEM::ui_button_interaction_system);
registry.addSystem<COMPONENT::ui_focus, COMPONENT::ui_button>(
    SYSTEM::ui_focus_navigation_system);
registry.addSystem<COMPONENT::input_context>(SYSTEM::input_context_system);
registry.addSystem<COMPONENT::hotkey>(SYSTEM::hotkey_system);
registry.addSystem<COMPONENT::ui_cursor, COMPONENT::ui_button>(
    SYSTEM::ui_cursor_system);

// Create input context
auto contextMgr = registry.spawnEntity();
registry.addComponent(contextMgr, COMPONENT::input_context{
    COMPONENT::input_context::Context::UI_MENU
});

// Create cursor
auto cursor = registry.spawnEntity();
registry.addComponent(cursor, COMPONENT::ui_cursor{});

// Create focusable buttons
for (int i = 0; i < 3; i++) {
    auto button = registry.spawnEntity();
    
    auto& btn = registry.addComponent(button, COMPONENT::ui_button{
        {300, 200.0f + i * 60.0f, 200, 40},
        "Button " + std::to_string(i + 1)
    });
    btn.onClick = [i]() { std::cout << "Button " << i << std::endl; };
    
    // Add focus (first button starts focused)
    registry.addComponent(button, COMPONENT::ui_focus{i == 0, i});
}

// Add hotkeys
auto hotkeyEsc = registry.spawnEntity();
auto& hk = registry.addComponent(hotkeyEsc, COMPONENT::hotkey{KEY_ESCAPE});
hk.onPressed = []() { std::cout << "Back to menu" << std::endl; };

// Game loop
while (!WindowShouldClose()) {
    registry.runSystems();
    
    BeginDrawing();
    ClearBackground(BLACK);
    SYSTEM::render_all_ui(registry);
    
    // Draw focus indicator
    auto& focuses = registry.getComponents<COMPONENT::ui_focus>();
    auto& buttons = registry.getComponents<COMPONENT::ui_button>();
    for (size_t i = 0; i < focuses.size(); i++) {
        if (focuses[i] && focuses[i]->hasFocus && buttons[i]) {
            DrawRectangleLinesEx(buttons[i]->bounds, 3.0f, YELLOW);
        }
    }
    
    EndDrawing();
}
```

## Integration with Game

### Switching Contexts

```cpp
// Enter menu from gameplay
ctx->previousContext = ctx->currentContext;
ctx->currentContext = COMPONENT::input_context::Context::UI_MENU;

// Return to gameplay
ctx->currentContext = ctx->previousContext;
```

### Conditional Input Processing

```cpp
// In your control system
void control_system(Registry& registry, ...) {
    auto& contexts = registry.getComponents<COMPONENT::input_context>();
    
    // Check if game input is blocked
    bool blocked = false;
    for (auto& ctx : contexts) {
        if (ctx && ctx->blockGameInput) {
            blocked = true;
            break;
        }
    }
    
    if (blocked) return; // Don't process game input
    
    // Normal game input processing...
}
```

## Best Practices

1. **Always create an input context manager** at startup
2. **Add ui_focus to all interactive elements** for keyboard navigation
3. **Use hotkeys for common actions** (ESC, F1, etc.)
4. **Create a cursor entity** for automatic cursor management
5. **Block game input when in menus** to prevent accidents
6. **Provide visual feedback** for focused elements
7. **Support both mouse and keyboard** navigation
8. **Test with gamepad** if targeting console/controller users

## Common Patterns

### Pause Menu
```cpp
if (IsKeyPressed(KEY_ESCAPE)) {
    if (gameState == PLAYING) {
        ctx->currentContext = Context::PAUSED;
        showPauseMenu();
    }
}
```

### Settings Page
```cpp
// All settings UI elements should have ui_focus
// Use Tab navigation for accessibility
// Provide hotkeys for common actions (Apply, Cancel)
```

### Modal Dialogs
```cpp
// Create high z-index panel
// Block all input except dialog buttons
// ESC to close
```

## Future Enhancements

- Text input field support
- Drag-and-drop
- Context menus (right-click)
- Touch input support
- Accessibility features (screen reader, high contrast)
