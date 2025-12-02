# UI Menu System Documentation

## Overview

The UI Menu System provides a complete ECS-based solution for creating interactive menus, settings pages, and UI elements in your game.

## Components

### UI Elements

- **ui_panel**: Container/background for UI elements
  - Configurable size, colors, borders, z-index for layering

- **ui_button**: Clickable button with hover/press states
  - Supports onClick callbacks
  - Customizable colors for normal/hover/pressed states

- **ui_label**: Text display
  - Position, text, color, font size

- **ui_slider**: Value adjustment slider
  - Min/max values, drag interaction
  - onValueChanged callback

- **ui_toggle**: Checkbox/toggle switch
  - On/off state with visual feedback
  - onToggle callback

- **menu_page**: Page state management
  - Track current page (MAIN_MENU, SETTINGS, PAUSE, etc.)
  - Navigation history

## Systems

### Interaction Systems
- `ui_button_interaction_system`: Handles button hover, press, and click
- `ui_slider_interaction_system`: Handles slider dragging and value updates
- `ui_toggle_interaction_system`: Handles toggle clicks

### Rendering Systems
- `ui_panel_render_system`: Renders panels with z-ordering
- `ui_button_render_system`: Renders buttons with state colors
- `ui_label_render_system`: Renders text labels
- `ui_slider_render_system`: Renders sliders with handles
- `ui_toggle_render_system`: Renders toggles with checkmarks
- `render_all_ui`: Unified system that renders all UI in correct order

## Usage Example

### Basic Settings Page

```cpp
// Register components
registry.registerComponent<COMPONENT::ui_panel>();
registry.registerComponent<COMPONENT::ui_button>();
registry.registerComponent<COMPONENT::ui_label>();
registry.registerComponent<COMPONENT::ui_slider>();
registry.registerComponent<COMPONENT::ui_toggle>();

// Register systems
registry.addSystem<COMPONENT::ui_button>(SYSTEM::ui_button_interaction_system);
registry.addSystem<COMPONENT::ui_slider>(SYSTEM::ui_slider_interaction_system);
registry.addSystem<COMPONENT::ui_toggle>(SYSTEM::ui_toggle_interaction_system);

// Create panel
auto panel = registry.spawnEntity();
registry.addComponent(panel, COMPONENT::ui_panel{
    {200, 50, 400, 500},  // x, y, width, height
    {30, 30, 30, 240},    // background color
    WHITE,                 // border color
    3.0f                   // border thickness
});

// Create button with callback
auto button = registry.spawnEntity();
auto& btn = registry.addComponent(button, COMPONENT::ui_button{
    {300, 400, 150, 40},
    "Apply"
});
btn.onClick = []() {
    std::cout << "Button clicked!" << std::endl;
};

// Create slider with callback
auto slider = registry.spawnEntity();
auto& sld = registry.addComponent(slider, COMPONENT::ui_slider{
    {220, 185, 350, 15},
    0.0f, 100.0f, 50.0f  // min, max, current
});
sld.onValueChanged = [](float value) {
    std::cout << "Value: " << value << std::endl;
};

// In game loop
registry.runSystems();
SYSTEM::render_all_ui(registry);
```

### Multi-Page Navigation

See `engine/test/ui_multi_page_example.cpp` for a complete example with:
- Main menu
- Settings page
- Pause menu
- Page transitions

## Key Features

- **ECS-based**: Fully integrated with your entity component system
- **Callback system**: Easy event handling with lambdas
- **State management**: Automatic hover/press state tracking
- **Layered rendering**: Z-index support for overlapping UI
- **Flexible styling**: Customizable colors, sizes, fonts
- **Mouse interaction**: Built-in collision detection and input handling

## Examples

Two complete examples are provided:

1. **ui_menu_example.cpp**: Single settings page with all UI elements
2. **ui_multi_page_example.cpp**: Multi-page menu system with navigation

Build and run them to see the system in action!

## Integration Tips

1. Register all UI components at startup
2. Add interaction systems to your registry
3. Create UI entities for your pages
4. Use visibility flags to show/hide pages
5. Call `render_all_ui()` after your game rendering
6. Systems automatically handle mouse input

## Future Enhancements

Potential additions:
- Dropdown menus
- Text input fields
- Scrollable panels
- Tooltips
- Animations/transitions
- Keyboard navigation
- Gamepad support
