# UI System Documentation

## Table of Contents
1. [Overview](#overview)
2. [Core Concepts](#core-concepts)
3. [UI Components](#ui-components)
4. [UI Systems](#ui-systems)
5. [Usage Examples](#usage-examples)
6. [Best Practices](#best-practices)

---

## Overview

The R-Type engine features a comprehensive UI system built on the Entity-Component-System (ECS) architecture. It provides interactive UI elements, menu management, input handling, and visual feedback for creating game interfaces, menus, and HUD elements.

### Key Features
- **Interactive UI elements** - Buttons, sliders, toggles, labels, panels
- **Input context management** - Switch between gameplay and UI input modes
- **Focus navigation** - Keyboard/gamepad navigation through UI elements
- **Hotkey support** - Global keyboard shortcuts with modifiers
- **Custom cursors** - Context-aware cursor changes
- **Menu page management** - State machine for different menu screens
- **Health bars and HUD** - In-game UI overlays
- **Callback system** - Event-driven button clicks and value changes
- **Z-ordering** - Layer management for overlapping UI

---

## Core Concepts

### UI Architecture

The UI system follows the ECS pattern:
- **UI Components** hold data (bounds, colors, text, state)
- **UI Systems** handle logic (interaction, rendering, navigation)
- **Callbacks** connect UI events to game logic

### UI Rendering Order

UI elements are rendered in specific order for proper layering:
1. **Panels** (background containers) - lowest layer
2. **Labels** (text)
3. **Sliders** (value controls)
4. **Toggles** (checkboxes)
5. **Buttons** (interactive) - highest layer

### Input Context System

The UI system uses **input contexts** to control which input systems are active:
- `GAMEPLAY` - Normal game controls, UI disabled
- `UI_MENU` - Menu navigation active, game controls blocked
- `UI_TEXT_INPUT` - Text input fields active
- `PAUSED` - Limited controls (unpause only)
- `CUTSCENE` - Skip only

This prevents accidental game actions while in menus and vice versa.

---

## UI Components

### UI Panel Component

**File:** `engine/components/include/ui_menu.hpp`

Container for organizing UI elements with background and border.

```cpp
#include "ui_menu.hpp"

// Create panel
Rectangle bounds = {100, 100, 400, 500};  // x, y, width, height
auto panel = rtype::engine::component::ui_panel(
    bounds,
    {30, 30, 30, 200},      // Background color (RGBA)
    WHITE,                   // Border color
    2.0f                     // Border thickness
);

// Customize panel
panel.backgroundColor = {50, 50, 50, 220};
panel.borderThickness = 3.0f;
panel.visible = true;
panel.zIndex = 0;  // Rendering order (higher = on top)
```

**Properties:**
- `bounds` (Rectangle) - Position and size
- `backgroundColor` (Color) - Background fill color
- `borderColor` (Color) - Border color
- `borderThickness` (float) - Border line thickness
- `visible` (bool) - Is panel visible
- `zIndex` (int) - Rendering layer (higher renders on top)

---

### UI Button Component

**File:** `engine/components/include/ui_menu.hpp`

Interactive clickable button with hover states and callbacks.

```cpp
#include "ui_menu.hpp"

// Create button
Rectangle buttonBounds = {150, 200, 200, 50};
auto button = rtype::engine::component::ui_button(buttonBounds, "Play Game");

// Customize colors
button.normalColor = {60, 60, 60, 255};
button.hoverColor = {80, 80, 80, 255};
button.pressedColor = {40, 40, 40, 255};
button.textColor = WHITE;
button.fontSize = 24;

// Set callback
button.onClick = []() {
    std::cout << "Button clicked!" << std::endl;
    // Start game, change menu, etc.
};

// Check state
if (button.isHovered) {
    // Mouse is over button
}
if (button.isPressed) {
    // Button is being clicked
}
```

**Properties:**
- `bounds` (Rectangle) - Button position and size
- `text` (std::string) - Button label
- `normalColor` (Color) - Default state color
- `hoverColor` (Color) - Mouse hover color
- `pressedColor` (Color) - Clicked state color
- `textColor` (Color) - Text color
- `fontSize` (int) - Text size
- `isHovered` (bool) - Is mouse hovering (read-only)
- `isPressed` (bool) - Is button pressed (read-only)
- `visible` (bool) - Is button visible
- `onClick` (std::function<void()>) - Click callback

---

### UI Label Component

**File:** `engine/components/include/ui_menu.hpp`

Static text display for titles, descriptions, and information.

```cpp
#include "ui_menu.hpp"

// Create label
Vector2 position = {100, 50};
auto label = rtype::engine::component::ui_label(
    position,
    "Main Menu",
    WHITE,
    36  // Font size
);

// Update text dynamically
label.text = "Score: " + std::to_string(score);
label.color = YELLOW;
label.fontSize = 20;
label.visible = true;
```

**Properties:**
- `position` (Vector2) - Label position (x, y)
- `text` (std::string) - Text to display
- `color` (Color) - Text color
- `fontSize` (int) - Font size
- `visible` (bool) - Is label visible

---

### UI Slider Component

**File:** `engine/components/include/ui_menu.hpp`

Draggable slider for adjusting numeric values (volume, brightness, etc.).

```cpp
#include "ui_menu.hpp"

// Create slider
Rectangle sliderBounds = {200, 300, 300, 20};
auto slider = rtype::engine::component::ui_slider(
    sliderBounds,
    0.0f,    // Min value
    100.0f,  // Max value
    50.0f    // Initial value
);

// Customize colors
slider.barColor = {60, 60, 60, 255};
slider.handleColor = {100, 100, 255, 255};

// Set callback for value changes
slider.onValueChanged = [](float value) {
    std::cout << "New value: " << value << std::endl;
    // Update volume, brightness, etc.
};

// Get current value
float currentValue = slider.currentValue;

// Check if being dragged
if (slider.isDragging) {
    // User is adjusting slider
}
```

**Properties:**
- `bounds` (Rectangle) - Slider position and size
- `minValue` (float) - Minimum value
- `maxValue` (float) - Maximum value
- `currentValue` (float) - Current value
- `barColor` (Color) - Background bar color
- `handleColor` (Color) - Draggable handle color
- `isDragging` (bool) - Is being dragged (read-only)
- `visible` (bool) - Is slider visible
- `onValueChanged` (std::function<void(float)>) - Value change callback

---

### UI Toggle Component

**File:** `engine/components/include/ui_menu.hpp`

Checkbox/toggle switch for boolean options.

```cpp
#include "ui_menu.hpp"

// Create toggle
Rectangle toggleBounds = {250, 400, 40, 20};
auto toggle = rtype::engine::component::ui_toggle(toggleBounds, false);  // Initially off

// Customize colors
toggle.onColor = {100, 255, 100, 255};   // Green when on
toggle.offColor = {60, 60, 60, 255};     // Gray when off

// Set callback
toggle.onToggle = [](bool isOn) {
    if (isOn) {
        std::cout << "Toggle enabled" << std::endl;
        // Enable fullscreen, sound, etc.
    } else {
        std::cout << "Toggle disabled" << std::endl;
    }
};

// Check state
if (toggle.isOn) {
    // Toggle is enabled
}
```

**Properties:**
- `bounds` (Rectangle) - Toggle position and size
- `isOn` (bool) - Toggle state (on/off)
- `onColor` (Color) - Color when enabled
- `offColor` (Color) - Color when disabled
- `visible` (bool) - Is toggle visible
- `onToggle` (std::function<void(bool)>) - State change callback

---

### Menu Page Component

**File:** `engine/components/include/ui_menu.hpp`

Manages different menu screens and navigation between them.

```cpp
#include "ui_menu.hpp"

using PageType = rtype::engine::component::menu_page::PageType;

// Create menu page
auto menuPage = rtype::engine::component::menu_page(PageType::MAIN_MENU);

// Navigate to different pages
menuPage.previousPage = menuPage.currentPage;
menuPage.currentPage = PageType::SETTINGS;
menuPage.isActive = true;

// Back navigation
menuPage.currentPage = menuPage.previousPage;

// Custom page
menuPage.currentPage = PageType::CUSTOM;
menuPage.customName = "Character Select";
```

**Page Types:**
- `MAIN_MENU` - Main menu screen
- `SETTINGS` - Settings/options menu
- `PAUSE` - Pause menu (in-game)
- `GAMEPLAY` - Active gameplay (no menu)
- `CREDITS` - Credits screen
- `CUSTOM` - Custom page (use `customName`)

**Properties:**
- `currentPage` (PageType) - Current active page
- `previousPage` (PageType) - Previous page for back navigation
- `isActive` (bool) - Is this page currently active
- `customName` (std::string) - Name for custom pages

---

### Health Bar Component

**File:** `engine/components/include/graph_ui.hpp`

Visual health display above entities.

```cpp
#include "graph_ui.hpp"

// Create health bar
auto healthBar = rtype::engine::component::health_bar(100.0f, 100.0f);  // current, max

// Customize appearance
healthBar.size = {60.0f, 8.0f};           // Width, height
healthBar.offset = {-30.0f, -25.0f};      // Offset from entity position
healthBar.fillColor = GREEN;               // Health color
healthBar.backgroundColor = RED;           // Background color
healthBar.borderColor = BLACK;             // Border color
healthBar.borderThickness = 1.0f;
healthBar.visible = true;

// Update health
healthBar.currentHealth -= damage;
if (healthBar.currentHealth < 0) {
    healthBar.currentHealth = 0;
}

// Color changes based on health
float healthPercent = healthBar.currentHealth / healthBar.maxHealth;
if (healthPercent < 0.3f) {
    healthBar.fillColor = RED;     // Low health
} else if (healthPercent < 0.6f) {
    healthBar.fillColor = YELLOW;  // Medium health
} else {
    healthBar.fillColor = GREEN;   // High health
}
```

**Properties:**
- `currentHealth` (float) - Current health value
- `maxHealth` (float) - Maximum health value
- `size` (Vector2) - Bar dimensions (width, height)
- `offset` (Vector2) - Offset from entity position
- `fillColor` (Color) - Health fill color
- `backgroundColor` (Color) - Empty portion color
- `borderColor` (Color) - Border color
- `borderThickness` (float) - Border line thickness
- `visible` (bool) - Is bar visible

---

### UI Focus Component

**File:** `engine/components/include/ui_input.hpp`

Marks UI elements that can receive keyboard/gamepad focus.

```cpp
#include "ui_input.hpp"

// Create focusable element
auto focus = rtype::engine::component::ui_focus(false, 0);  // not focused, tab index 0

// Tab order (lower index = earlier in sequence)
focus.tabIndex = 1;      // Second element
focus.canReceiveFocus = true;
focus.hasFocus = false;

// Give focus programmatically
focus.hasFocus = true;
```

**Properties:**
- `hasFocus` (bool) - Does this element have focus
- `tabIndex` (int) - Tab order (lower = earlier)
- `canReceiveFocus` (bool) - Can this element be focused

---

### Input Context Component

**File:** `engine/components/include/ui_input.hpp`

Controls which input systems are active (gameplay vs UI).

```cpp
#include "ui_input.hpp"

using Context = rtype::engine::component::input_context::Context;

// Create input context
auto context = rtype::engine::component::input_context(Context::GAMEPLAY);

// Switch to UI mode
context.previousContext = context.currentContext;
context.currentContext = Context::UI_MENU;
context.blockGameInput = true;   // Block game controls
context.blockUIInput = false;

// Return to gameplay
context.currentContext = context.previousContext;
context.blockGameInput = false;
context.blockUIInput = true;
```

**Context Types:**
- `GAMEPLAY` - Normal game controls active
- `UI_MENU` - Menu navigation active, game blocked
- `UI_TEXT_INPUT` - Text input active
- `PAUSED` - Game paused, limited controls
- `CUTSCENE` - Cutscene playing, skip only

**Properties:**
- `currentContext` (Context) - Current input mode
- `previousContext` (Context) - Previous mode for restoration
- `blockGameInput` (bool) - Block game controls
- `blockUIInput` (bool) - Block UI controls

---

### Hotkey Component

**File:** `engine/components/include/ui_input.hpp`

Global keyboard shortcuts with modifier support.

```cpp
#include "ui_input.hpp"

// Create hotkey (F1)
auto hotkey = rtype::engine::component::hotkey(KEY_F1);

// Set callback
hotkey.onPressed = []() {
    std::cout << "F1 pressed - Show help" << std::endl;
};

// Hotkey with modifiers (Ctrl+S)
auto saveHotkey = rtype::engine::component::hotkey(KEY_S);
saveHotkey.requireCtrl = true;
saveHotkey.onPressed = []() {
    std::cout << "Ctrl+S pressed - Save game" << std::endl;
};

// Multiple modifiers (Ctrl+Shift+D)
auto debugHotkey = rtype::engine::component::hotkey(KEY_D);
debugHotkey.requireCtrl = true;
debugHotkey.requireShift = true;
debugHotkey.onPressed = []() {
    std::cout << "Debug menu opened" << std::endl;
};

// Enable/disable hotkey
hotkey.enabled = false;  // Temporarily disable
```

**Properties:**
- `key` (int) - Key code (KEY_F1, KEY_ESCAPE, etc.)
- `requireCtrl` (bool) - Requires CTRL modifier
- `requireShift` (bool) - Requires SHIFT modifier
- `requireAlt` (bool) - Requires ALT modifier
- `onPressed` (std::function<void()>) - Callback when pressed
- `enabled` (bool) - Is hotkey active

---

### UI Cursor Component

**File:** `engine/components/include/ui_input.hpp`

Custom cursor appearance based on UI context.

```cpp
#include "ui_input.hpp"

using CursorType = rtype::engine::component::ui_cursor::CursorType;

// Create cursor
auto cursor = rtype::engine::component::ui_cursor();

// Change cursor based on context
cursor.currentType = CursorType::POINTER;    // Hand for buttons
cursor.currentType = CursorType::TEXT;       // I-beam for text input
cursor.currentType = CursorType::CROSSHAIR;  // Crosshair for aiming
cursor.currentType = CursorType::WAIT;       // Loading
cursor.currentType = CursorType::DISABLED;   // Not allowed

cursor.visible = true;
cursor.position = GetMousePosition();
cursor.color = WHITE;
```

**Cursor Types:**
- `DEFAULT` - Standard arrow
- `POINTER` - Hand pointer (clickable)
- `TEXT` - I-beam (text input)
- `CROSSHAIR` - Crosshair (aiming)
- `RESIZE` - Resize arrows
- `WAIT` - Loading/wait
- `DISABLED` - Not allowed

**Properties:**
- `currentType` (CursorType) - Current cursor appearance
- `visible` (bool) - Is cursor visible
- `position` (Vector2) - Cursor position
- `color` (Color) - Cursor color

---

### UI Navigation Component

**File:** `engine/components/include/ui_input.hpp`

Tracks gamepad/keyboard navigation state through UI elements.

```cpp
#include "ui_input.hpp"

// Create navigation
auto navigation = rtype::engine::component::ui_navigation();

navigation.currentFocusIndex = 0;
navigation.totalFocusableElements = 5;
navigation.wrapAround = true;           // Loop to start/end
navigation.navigationCooldown = 0.15f;  // Prevent rapid navigation
navigation.cooldownTimer = 0.0f;
```

**Properties:**
- `currentFocusIndex` (int) - Currently focused element index
- `totalFocusableElements` (int) - Total number of focusable elements
- `wrapAround` (bool) - Wrap to start/end when navigating
- `navigationCooldown` (float) - Cooldown between navigation inputs
- `cooldownTimer` (float) - Current cooldown timer

---

## UI Systems

Systems process UI components and handle interaction/rendering.

### UI Button Interaction System

**File:** `engine/systems/include/ui_menu_sys.hpp`

Handles mouse hover, click detection, and button callbacks.

```cpp
void ui_button_interaction_system(
    Registry& registry,
    hybrid_array<ui_button>& buttons
);
```

**Purpose:** Updates button states and triggers onClick callbacks.

**Behavior:**
- Checks mouse collision with button bounds
- Updates `isHovered` state
- Updates `isPressed` state
- Calls `onClick` callback when clicked

**Usage:** Call every frame before rendering.

---

### UI Slider Interaction System

**File:** `engine/systems/include/ui_menu_sys.hpp`

Handles slider dragging and value updates.

```cpp
void ui_slider_interaction_system(
    Registry& registry,
    hybrid_array<ui_slider>& sliders
);
```

**Purpose:** Updates slider values based on mouse drag.

**Behavior:**
- Detects mouse press on slider
- Tracks drag state
- Updates `currentValue` based on mouse X position
- Calls `onValueChanged` callback
- Clamps value to min/max range

---

### UI Toggle Interaction System

**File:** `engine/systems/include/ui_menu_sys.hpp`

Handles toggle clicks and state changes.

```cpp
void ui_toggle_interaction_system(
    Registry& registry,
    hybrid_array<ui_toggle>& toggles
);
```

**Purpose:** Toggles state on click and triggers callbacks.

**Behavior:**
- Detects mouse click on toggle bounds
- Flips `isOn` state
- Calls `onToggle` callback with new state

---

### UI Render Systems

**File:** `engine/systems/include/ui_menu_sys.hpp`

Individual render systems for each UI element type.

```cpp
// Render panels (backgrounds)
void ui_panel_render_system(Registry& registry, hybrid_array<ui_panel>& panels);

// Render buttons
void ui_button_render_system(Registry& registry, hybrid_array<ui_button>& buttons);

// Render labels (text)
void ui_label_render_system(Registry& registry, hybrid_array<ui_label>& labels);

// Render sliders
void ui_slider_render_system(Registry& registry, hybrid_array<ui_slider>& sliders);

// Render toggles
void ui_toggle_render_system(Registry& registry, hybrid_array<ui_toggle>& toggles);

// Unified render (all UI in correct order)
void render_all_ui(Registry& registry);
```

**Purpose:** Draw UI elements with proper styling and layering.

**Rendering Order:**
1. Panels (sorted by zIndex)
2. Labels
3. Sliders
4. Toggles
5. Buttons

---

### Health Bar Render System

**File:** `engine/systems/include/graph_ui_sys.hpp`

Renders health bars above entities.

```cpp
void health_bar_render_system(
    Registry& registry,
    hybrid_array<transform2d>& transforms,
    hybrid_array<health_bar>& healthBars
);
```

**Purpose:** Draws health bars at entity positions with offset.

**Behavior:**
- Calculates bar position from transform + offset
- Draws background (empty health)
- Draws fill based on health percentage
- Draws border

---

### UI Focus Navigation System

**File:** `engine/systems/include/ui_input_sys.hpp`

Handles keyboard/gamepad navigation through UI elements.

```cpp
void ui_focus_navigation_system(
    Registry& registry,
    hybrid_array<ui_focus>& focuses,
    hybrid_array<ui_button>& buttons
);
```

**Purpose:** Navigate UI with Tab/Arrow keys, activate with Enter/Space.

**Behavior:**
- Tab: Next element
- Shift+Tab: Previous element
- Arrow keys: Navigate up/down/left/right
- Enter/Space: Activate focused button
- Sorts elements by `tabIndex`
- Updates `hasFocus` flags

---

### Input Context System

**File:** `engine/systems/include/ui_input_sys.hpp`

Manages input contexts and blocks/unblocks input systems.

```cpp
void input_context_system(
    Registry& registry,
    hybrid_array<input_context>& contexts
);
```

**Purpose:** Switch between gameplay and UI input modes.

**Behavior:**
- Monitors context changes
- Blocks game input when in UI_MENU context
- Blocks UI input when in GAMEPLAY context
- Handles context transitions

---

### Hotkey System

**File:** `engine/systems/include/ui_input_sys.hpp`

Processes global hotkeys and modifier combinations.

```cpp
void hotkey_system(
    Registry& registry,
    hybrid_array<hotkey>& hotkeys
);
```

**Purpose:** Detect hotkey presses and trigger callbacks.

**Behavior:**
- Checks if key is pressed
- Verifies modifier requirements (Ctrl, Shift, Alt)
- Calls `onPressed` callback if enabled
- Processes all hotkeys each frame

---

### UI Cursor System

**File:** `engine/systems/include/ui_input_sys.hpp`

Updates cursor appearance based on UI hover state.

```cpp
void ui_cursor_system(
    Registry& registry,
    hybrid_array<ui_cursor>& cursors,
    hybrid_array<ui_button>& buttons
);
```

**Purpose:** Change cursor when hovering UI elements.

**Behavior:**
- Checks if mouse is over buttons
- Changes cursor to POINTER when hovering
- Resets to DEFAULT when not hovering
- Updates cursor position

---

### Gamepad UI Navigation System

**File:** `engine/systems/include/ui_input_sys.hpp`

Handles D-pad/analog stick navigation.

```cpp
void gamepad_ui_navigation_system(
    Registry& registry,
    hybrid_array<ui_navigation>& navigations,
    hybrid_array<ui_button>& buttons
);
```

**Purpose:** Navigate UI with gamepad.

**Behavior:**
- D-pad/Left stick: Navigate between elements
- A button: Confirm/activate
- B button: Back/cancel
- Respects navigation cooldown
- Wraps around if enabled

---

## Usage Examples

### Example 1: Simple Main Menu

```cpp
#include "Registry.hpp"
#include "ui_menu.hpp"

// Create menu page
auto menuEntity = registry.spawn_entity();
registry.addComponent(menuEntity, 
    rtype::engine::component::menu_page(
        rtype::engine::component::menu_page::PageType::MAIN_MENU
    )
);

// Create panel background
auto panelEntity = registry.spawn_entity();
auto panel = rtype::engine::component::ui_panel(
    {300, 200, 400, 400},  // Centered panel
    {20, 20, 40, 220},     // Dark background
    WHITE,
    3.0f
);
panel.zIndex = 0;  // Background layer
registry.addComponent(panelEntity, panel);

// Create title label
auto titleEntity = registry.spawn_entity();
registry.addComponent(titleEntity, 
    rtype::engine::component::ui_label({450, 230}, "R-TYPE", YELLOW, 48)
);

// Create Play button
auto playButton = registry.spawn_entity();
auto playBtn = rtype::engine::component::ui_button({400, 320}, "Play Game");
playBtn.onClick = []() {
    // Start game
    std::cout << "Starting game..." << std::endl;
};
registry.addComponent(playButton, playBtn);

// Create Settings button
auto settingsButton = registry.spawn_entity();
auto settingsBtn = rtype::engine::component::ui_button({400, 380}, "Settings");
settingsBtn.onClick = []() {
    // Open settings
    std::cout << "Opening settings..." << std::endl;
};
registry.addComponent(settingsButton, settingsBtn);

// Create Quit button
auto quitButton = registry.spawn_entity();
auto quitBtn = rtype::engine::component::ui_button({400, 440}, "Quit");
quitBtn.onClick = []() {
    // Exit game
    std::cout << "Quitting..." << std::endl;
};
registry.addComponent(quitButton, quitBtn);

// In game loop:
// Update
registry.run_system(ui_button_interaction_system);

// Render
BeginDrawing();
ClearBackground(BLACK);
registry.run_system(render_all_ui);
EndDrawing();
```

---

### Example 2: Settings Menu with Sliders and Toggles

```cpp
// Settings panel
auto settingsPanel = registry.spawn_entity();
registry.addComponent(settingsPanel, 
    rtype::engine::component::ui_panel({250, 150, 500, 500})
);

// Title
auto titleLabel = registry.spawn_entity();
registry.addComponent(titleLabel,
    rtype::engine::component::ui_label({450, 180}, "Settings", WHITE, 36)
);

// Volume slider
auto volumeSlider = registry.spawn_entity();
auto volSlider = rtype::engine::component::ui_slider(
    {300, 250, 400, 20},
    0.0f, 100.0f, 50.0f  // Min, max, initial
);
volSlider.onValueChanged = [](float value) {
    // Update game volume
    SetMasterVolume(value / 100.0f);
    std::cout << "Volume: " << value << "%" << std::endl;
};
registry.addComponent(volumeSlider, volSlider);

// Volume label
auto volLabel = registry.spawn_entity();
registry.addComponent(volLabel,
    rtype::engine::component::ui_label({300, 230}, "Volume", WHITE, 20)
);

// Fullscreen toggle
auto fullscreenToggle = registry.spawn_entity();
auto fsToggle = rtype::engine::component::ui_toggle({300, 320, 40, 20}, false);
fsToggle.onToggle = [](bool isOn) {
    if (isOn) {
        ToggleFullscreen();
        std::cout << "Fullscreen enabled" << std::endl;
    } else {
        ToggleFullscreen();
        std::cout << "Fullscreen disabled" << std::endl;
    }
};
registry.addComponent(fullscreenToggle, fsToggle);

// Fullscreen label
auto fsLabel = registry.spawn_entity();
registry.addComponent(fsLabel,
    rtype::engine::component::ui_label({350, 318}, "Fullscreen", WHITE, 20)
);

// Back button
auto backButton = registry.spawn_entity();
auto backBtn = rtype::engine::component::ui_button({450, 550}, "Back");
backBtn.onClick = []() {
    // Return to main menu
    std::cout << "Returning to main menu..." << std::endl;
};
registry.addComponent(backButton, backBtn);

// Update systems
registry.run_system(ui_button_interaction_system);
registry.run_system(ui_slider_interaction_system);
registry.run_system(ui_toggle_interaction_system);
```

---

### Example 3: Health Bar System

```cpp
// Create player with health bar
auto player = registry.spawn_entity();

// Transform
registry.addComponent(player, 
    rtype::engine::component::transform2d({400, 300})
);

// Sprite (player graphics)
registry.addComponent(player,
    rtype::engine::component::sprite("assets/player.png")
);

// Health bar
auto healthBar = rtype::engine::component::health_bar(100.0f, 100.0f);
healthBar.size = {50.0f, 6.0f};
healthBar.offset = {-25.0f, -30.0f};  // Above player
healthBar.fillColor = GREEN;
healthBar.backgroundColor = RED;
registry.addComponent(player, healthBar);

// In gameplay system (when taking damage):
auto& hpBar = registry.getComponent<health_bar>(player);
hpBar.currentHealth -= damageAmount;

// Change color based on health
float healthPercent = hpBar.currentHealth / hpBar.maxHealth;
if (healthPercent < 0.3f) {
    hpBar.fillColor = RED;
} else if (healthPercent < 0.6f) {
    hpBar.fillColor = YELLOW;
} else {
    hpBar.fillColor = GREEN;
}

// Render (with game rendering)
registry.run_system(sprite_render_system);
registry.run_system(health_bar_render_system);
```

---

### Example 4: Keyboard Navigation

```cpp
// Create focusable buttons
std::vector<Entity> buttons;
for (int i = 0; i < 3; i++) {
    auto btnEntity = registry.spawn_entity();
    
    // Button
    auto btn = rtype::engine::component::ui_button(
        {400, 300.0f + i * 60.0f, 200, 50},
        "Button " + std::to_string(i + 1)
    );
    registry.addComponent(btnEntity, btn);
    
    // Focus
    auto focus = rtype::engine::component::ui_focus(i == 0, i);  // First button focused
    registry.addComponent(btnEntity, focus);
    
    buttons.push_back(btnEntity);
}

// In game loop:
// Update focus navigation
registry.run_system(ui_focus_navigation_system);

// Update button interaction
registry.run_system(ui_button_interaction_system);

// Render
registry.run_system(render_all_ui);

// Player can now:
// - Press Tab to cycle through buttons
// - Press Enter/Space to activate focused button
// - Use arrow keys to navigate
```

---

### Example 5: Input Context Switching

```cpp
// Create input context manager
auto contextEntity = registry.spawn_entity();
auto context = rtype::engine::component::input_context(
    rtype::engine::component::input_context::Context::GAMEPLAY
);
registry.addComponent(contextEntity, context);

// In game loop:
// Open pause menu
if (IsKeyPressed(KEY_ESCAPE)) {
    auto& ctx = registry.getComponent<input_context>(contextEntity);
    ctx.previousContext = ctx.currentContext;
    ctx.currentContext = input_context::Context::UI_MENU;
    ctx.blockGameInput = true;   // Block game controls
    ctx.blockUIInput = false;    // Enable UI controls
}

// Close pause menu
if (IsKeyPressed(KEY_ESCAPE) && context.currentContext == input_context::Context::UI_MENU) {
    auto& ctx = registry.getComponent<input_context>(contextEntity);
    ctx.currentContext = ctx.previousContext;  // Return to gameplay
    ctx.blockGameInput = false;
    ctx.blockUIInput = true;
}

// Run context system
registry.run_system(input_context_system);

// Game input systems respect context
if (!context.blockGameInput) {
    registry.run_system(input_polling_system);
    registry.run_system(input_to_movement_system);
}

// UI systems respect context
if (!context.blockUIInput) {
    registry.run_system(ui_button_interaction_system);
    registry.run_system(ui_focus_navigation_system);
}
```

---

### Example 6: Hotkeys

```cpp
// Create hotkey manager entity
auto hotkeyEntity = registry.spawn_entity();

// F1 - Help
auto helpHotkey = rtype::engine::component::hotkey(KEY_F1);
helpHotkey.onPressed = []() {
    std::cout << "Opening help..." << std::endl;
};
registry.addComponent(hotkeyEntity, helpHotkey);

// Ctrl+S - Quick save
auto saveEntity = registry.spawn_entity();
auto saveHotkey = rtype::engine::component::hotkey(KEY_S);
saveHotkey.requireCtrl = true;
saveHotkey.onPressed = []() {
    std::cout << "Quick save!" << std::endl;
};
registry.addComponent(saveEntity, saveHotkey);

// Ctrl+Shift+D - Debug menu
auto debugEntity = registry.spawn_entity();
auto debugHotkey = rtype::engine::component::hotkey(KEY_D);
debugHotkey.requireCtrl = true;
debugHotkey.requireShift = true;
debugHotkey.onPressed = []() {
    std::cout << "Debug menu toggled" << std::endl;
};
registry.addComponent(debugEntity, debugHotkey);

// In game loop:
registry.run_system(hotkey_system);
```

---

### Example 7: Complete UI Loop

```cpp
void UIGameLoop(Registry& registry) {
    
    while (!WindowShouldClose()) {
        
        // === UPDATE PHASE ===
        
        // Update input context
        registry.run_system(input_context_system);
        
        // Process hotkeys
        registry.run_system(hotkey_system);
        
        // Update UI interactions
        registry.run_system(ui_button_interaction_system);
        registry.run_system(ui_slider_interaction_system);
        registry.run_system(ui_toggle_interaction_system);
        
        // Update navigation
        registry.run_system(ui_focus_navigation_system);
        registry.run_system(ui_cursor_system);
        
        // === RENDER PHASE ===
        BeginDrawing();
        ClearBackground(BLACK);
        
        // Render game (if not in menu)
        auto& context = registry.getComponent<input_context>(contextEntity);
        if (context.currentContext == input_context::Context::GAMEPLAY) {
            // Render game sprites, etc.
            registry.run_system(sprite_render_system);
            registry.run_system(health_bar_render_system);
        }
        
        // Always render UI on top
        registry.run_system(render_all_ui);
        
        EndDrawing();
    }
}
```

---

## Best Practices

### 1. UI Layer Management

Use zIndex for proper layering:
```cpp
panel.zIndex = 0;      // Background
contentPanel.zIndex = 1;  // Content
tooltipPanel.zIndex = 100;  // Always on top
```

### 2. Callback Safety

Always check if callbacks exist before using:
```cpp
if (button.onClick) {
    button.onClick();
}
```

### 3. Input Context Discipline

Always switch contexts properly:
```cpp
// Save previous context before switching
context.previousContext = context.currentContext;
context.currentContext = newContext;

// Block appropriate inputs
context.blockGameInput = (newContext == Context::UI_MENU);
```

### 4. Focus Management

Set initial focus explicitly:
```cpp
// First button gets focus
firstButton.hasFocus = true;

// Ensure proper tab indices
button1.tabIndex = 0;
button2.tabIndex = 1;
button3.tabIndex = 2;
```

### 5. UI Positioning

Use consistent spacing and alignment:
```cpp
const float BUTTON_SPACING = 60.0f;
const float PANEL_PADDING = 20.0f;

for (int i = 0; i < buttonCount; i++) {
    float y = panelY + PANEL_PADDING + (i * BUTTON_SPACING);
    buttons[i].bounds.y = y;
}
```

### 6. Visibility Management

Hide UI when not needed:
```cpp
// Hide pause menu during gameplay
if (context.currentContext == Context::GAMEPLAY) {
    pauseMenu.visible = false;
} else {
    pauseMenu.visible = true;
}
```

### 7. Callback Captures

Use capture by value for safety:
```cpp
// Good - captures value
float volume = 50.0f;
slider.onValueChanged = [volume](float newValue) {
    SetVolume(newValue);
};

// Careful with references
auto& player = getPlayer();
button.onClick = [&player]() {  // Reference can become invalid
    player.jump();
};
```

### 8. System Order

Process UI systems in correct order:
1. Context management
2. Hotkeys
3. Interaction systems
4. Navigation systems
5. Render systems

### 9. Performance

Avoid unnecessary updates:
```cpp
// Only process visible UI
if (!button.visible) continue;

// Cache button count
int buttonCount = buttons.size();
```

### 10. Responsive Design

Scale UI with screen size:
```cpp
float screenWidth = GetScreenWidth();
float screenHeight = GetScreenHeight();

panel.bounds.x = (screenWidth - panel.bounds.width) / 2;  // Center
panel.bounds.y = (screenHeight - panel.bounds.height) / 2;
```

---

## Common Issues & Solutions

### Issue: Button not responding

**Solution:**
- Ensure `visible` is true
- Check bounds are in screen space
- Verify interaction system is running
- Check if input context is blocking UI input

### Issue: UI rendering behind game

**Solution:**
- Render UI after game elements
- Use higher zIndex for UI panels
- Call `render_all_ui()` last

### Issue: Tab navigation not working

**Solution:**
- Add `ui_focus` component to buttons
- Set proper `tabIndex` values
- Run `ui_focus_navigation_system`
- Ensure `canReceiveFocus` is true

### Issue: Callbacks not firing

**Solution:**
```cpp
// Check callback is set
if (!button.onClick) {
    button.onClick = []() { /* do something */ };
}

// Ensure button is interacted with
registry.run_system(ui_button_interaction_system);
```

### Issue: Input context not blocking

**Solution:**
```cpp
// Explicitly block inputs
context.blockGameInput = true;
context.blockUIInput = false;

// Run input blocker system
registry.run_system(input_blocker_system);
```

### Issue: Slider value not updating

**Solution:**
- Run `ui_slider_interaction_system`
- Check slider is visible
- Verify bounds are correct
- Ensure mouse button is being pressed

---

## Additional Resources

- **Graphics System** - See `Graphics_System.md`
- **Input System** - See `Input_System.md`
- **ECS Registry** - See `engine.md`
- **Component Registration** - See `Components_registering.md`
- **Raylib GUI** - [raylib.com](https://www.raylib.com/)

---

**End of UI System Documentation**
