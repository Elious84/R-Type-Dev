# UI System Quick Reference Card

## Build & Run Test

```bash
cd engine
./build_and_run_ui_test.sh
```

## Basic Setup

```cpp
// 1. Register components
registry.registerComponent<COMPONENT::ui_panel>();
registry.registerComponent<COMPONENT::ui_button>();
registry.registerComponent<COMPONENT::ui_label>();
registry.registerComponent<COMPONENT::ui_slider>();
registry.registerComponent<COMPONENT::ui_toggle>();
registry.registerComponent<COMPONENT::ui_focus>();
registry.registerComponent<COMPONENT::input_context>();
registry.registerComponent<COMPONENT::hotkey>();
registry.registerComponent<COMPONENT::ui_cursor>();

// 2. Register systems
registry.addSystem<COMPONENT::ui_button>(SYSTEM::ui_button_interaction_system);
registry.addSystem<COMPONENT::ui_slider>(SYSTEM::ui_slider_interaction_system);
registry.addSystem<COMPONENT::ui_toggle>(SYSTEM::ui_toggle_interaction_system);
registry.addSystem<COMPONENT::ui_focus, COMPONENT::ui_button>(SYSTEM::ui_focus_navigation_system);
registry.addSystem<COMPONENT::input_context>(SYSTEM::input_context_system);
registry.addSystem<COMPONENT::hotkey>(SYSTEM::hotkey_system);
registry.addSystem<COMPONENT::ui_cursor, COMPONENT::ui_button>(SYSTEM::ui_cursor_system);

// 3. Create input context & cursor
auto ctx = registry.spawnEntity();
registry.addComponent(ctx, COMPONENT::input_context{Context::UI_MENU});
auto cursor = registry.spawnEntity();
registry.addComponent(cursor, COMPONENT::ui_cursor{});

// 4. In game loop
registry.runSystems();
SYSTEM::render_all_ui(registry);
```

## Create UI Elements

### Panel
```cpp
auto panel = registry.spawnEntity();
registry.addComponent(panel, COMPONENT::ui_panel{
    {x, y, width, height},  // bounds
    {30, 30, 30, 240},      // background color
    WHITE,                   // border color
    3.0f                     // border thickness
});
```

### Button
```cpp
auto button = registry.spawnEntity();
auto& btn = registry.addComponent(button, COMPONENT::ui_button{
    {x, y, width, height},
    "Button Text"
});
btn.onClick = []() { /* action */ };
registry.addComponent(button, COMPONENT::ui_focus{false, 0}); // for keyboard nav
```

### Label
```cpp
auto label = registry.spawnEntity();
registry.addComponent(label, COMPONENT::ui_label{
    {x, y},
    "Label Text",
    WHITE,
    20  // font size
});
```

### Slider
```cpp
auto slider = registry.spawnEntity();
auto& sld = registry.addComponent(slider, COMPONENT::ui_slider{
    {x, y, width, height},
    0.0f,   // min
    100.0f, // max
    50.0f   // current
});
sld.onValueChanged = [](float value) { /* action */ };
```

### Toggle
```cpp
auto toggle = registry.spawnEntity();
auto& tgl = registry.addComponent(toggle, COMPONENT::ui_toggle{
    {x, y, width, height},
    false  // initial state
});
tgl.onToggle = [](bool state) { /* action */ };
```

### Hotkey
```cpp
auto hotkey = registry.spawnEntity();
auto& hk = registry.addComponent(hotkey, COMPONENT::hotkey{KEY_F1});
hk.requireCtrl = false;  // optional
hk.requireShift = false; // optional
hk.requireAlt = false;   // optional
hk.onPressed = []() { /* action */ };
```

## Show/Hide Pages

```cpp
void setPageVisible(Registry& registry,
                    const std::vector<Entity>& entities,
                    bool visible) {
    auto& panels = registry.getComponents<COMPONENT::ui_panel>();
    auto& buttons = registry.getComponents<COMPONENT::ui_button>();
    auto& labels = registry.getComponents<COMPONENT::ui_label>();
    auto& sliders = registry.getComponents<COMPONENT::ui_slider>();
    auto& toggles = registry.getComponents<COMPONENT::ui_toggle>();
    auto& focuses = registry.getComponents<COMPONENT::ui_focus>();

    for (const auto& entity : entities) {
        size_t id = entity.getId();
        if (panels[id]) panels[id]->visible = visible;
        if (buttons[id]) buttons[id]->visible = visible;
        if (labels[id]) labels[id]->visible = visible;
        if (sliders[id]) sliders[id]->visible = visible;
        if (toggles[id]) toggles[id]->visible = visible;
        if (focuses[id]) focuses[id]->canReceiveFocus = visible;
    }
}
```

## Input Context Switching

```cpp
// Enter menu
inputContext.currentContext = COMPONENT::input_context::Context::UI_MENU;

// Enter gameplay
inputContext.currentContext = COMPONENT::input_context::Context::GAMEPLAY;

// Pause
inputContext.currentContext = COMPONENT::input_context::Context::PAUSED;
```

## Draw Focus Indicators

```cpp
auto& focuses = registry.getComponents<COMPONENT::ui_focus>();
auto& buttons = registry.getComponents<COMPONENT::ui_button>();

for (size_t i = 0; i < focuses.size(); i++) {
    if (focuses[i] && focuses[i]->hasFocus && buttons[i]) {
        Rectangle bounds = buttons[i]->bounds;
        DrawRectangleLinesEx({
            bounds.x - 5, bounds.y - 5,
            bounds.width + 10, bounds.height + 10
        }, 3.0f, YELLOW);
    }
}
```

## Common Hotkeys

```cpp
KEY_F1          // Help
KEY_ESCAPE      // Back/Pause
KEY_ENTER       // Confirm
KEY_SPACE       // Activate
KEY_TAB         // Navigate
KEY_S + Ctrl    // Save
KEY_Q + Ctrl    // Quit
KEY_F11         // Fullscreen
```

## Component Includes

```cpp
#include "ui_menu.hpp"       // UI components
#include "ui_menu_sys.hpp"   // UI systems
#include "ui_input.hpp"      // Input components
#include "ui_input_sys.hpp"  // Input systems
```

## Control Scheme

| Action | Mouse | Keyboard | Gamepad |
|--------|-------|----------|---------|
| Navigate | Move | Tab/Arrows | D-Pad |
| Select | Click | Enter/Space | A |
| Back | - | ESC | B |
| Drag | Hold+Drag | - | - |

## Files to Check

- **main_ui_test.cpp** - Complete working example
- **ui_test_guide.md** - Full test documentation
- **ui_system_summary.md** - Complete overview
- **ui_menu_system.md** - Menu system docs
- **ui_input_control_systems.md** - Input system docs

## Troubleshooting

**Build fails?**
- Check raylib is installed
- Verify CMake 3.10+
- Ensure C++17 support

**No input response?**
- Ensure window has focus
- Check systems are registered
- Verify components are added

**UI not visible?**
- Check visible flags
- Verify render_all_ui() is called
- Check z-index ordering

**Focus not working?**
- Add ui_focus component
- Set canReceiveFocus = true
- Check tabIndex values

## Performance Tips

- Only process visible elements
- Use z-index for layering
- Batch similar operations
- Minimize callback complexity
- Cache frequently accessed components

## Best Practices

1. Always create input context manager
2. Add ui_focus to interactive elements
3. Use hotkeys for common actions
4. Provide visual feedback
5. Support both mouse and keyboard
6. Test with all input methods
7. Block game input in menus
8. Use consistent styling
