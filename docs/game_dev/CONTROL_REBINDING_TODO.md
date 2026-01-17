# Control Rebinding Implementation TODO

## Current Status
The Controls menu in the pause menu currently displays static labels showing the default key bindings. It serves as a reference but doesn't allow rebinding.

## What Exists
- `ui_control_binding` component in `engine/components/include/ui_pause_menu.hpp`
- `input_mapping` component in `engine/components/include/inp_input_mapping.hpp`
- Static labels in `games/rtype/entity_files/pause_menu.json`

## What's Needed to Implement Rebinding

### 1. Replace Labels with Interactive Buttons
In `games/rtype/entity_files/pause_menu.json`, replace the control labels with buttons that have `ui_control_binding` components:

```json
{
    "name": "ControlUpButton",
    "components": {
        "ui_button": {
            "x": 250, "y": 200,
            "width": 300, "height": 30,
            "text": "Move Up: UP ARROW"
        },
        "ui_control_binding": {
            "actionName": "Move Up",
            "keyCode": 265
        },
        "ui_menu_tag": {"menu": 4, "zIndex": 102},
        "ui_focus": {"hasFocus": false, "tabIndex": 40}
    }
}
```

### 2. Create Control Rebinding System
Create `engine/systems/src/ui_control_rebinding_sys.cpp`:

```cpp
void ui_control_rebinding_system(
    Registry& registry,
    containers::hybrid_array<component::ui_control_binding>& bindings,
    containers::hybrid_array<component::ui_button>& buttons
) {
    for (size_t i = 0; i < bindings.size(); i++) {
        if (!bindings[i] || !buttons[i]) continue;
        
        auto& binding = bindings[i].value();
        auto& button = buttons[i].value();
        
        if (!button.visible) continue;
        
        // If waiting for input
        if (binding.isWaitingForInput) {
            button.text = binding.actionName + ": Press any key...";
            
            // Check for any key press
            int key = GetKeyPressed();
            if (key != 0) {
                binding.keyCode = key;
                binding.isWaitingForInput = false;
                
                // Update button text
                button.text = binding.actionName + ": " + GetKeyName(key);
                
                // TODO: Update the actual input_mapping component
                // TODO: Save to config file
            }
        } else {
            // If button clicked, start waiting for input
            if (button.isPressed) {
                binding.isWaitingForInput = true;
                button.isPressed = false;
            }
        }
    }
}
```

### 3. Register the System
In `GameEngine.cpp`, add:

```cpp
this->_registry.addSystem<COMPONENT::ui_control_binding, COMPONENT::ui_button>(
    SYS_TYPE::LOGIC,
    [](const float&, auto& reg, auto& bindings, auto& buttons) {
        SYSTEM::ui_control_rebinding_system(reg, bindings, buttons);
    }
);
```

### 4. Link to Input Mapping
Update the `input_mapping` component when a key is rebound:
- Find the player's `input_mapping` component
- Update the binding for the specific action
- Save to a config file for persistence

### 5. Add Visual Feedback
- Highlight the button being rebound
- Show "Press ESC to cancel" message
- Prevent duplicate key bindings
- Add a "Reset to Defaults" button

## Complexity Estimate
- **Time**: 2-4 hours
- **Files to modify**: 4-6 files
- **New systems**: 1 (control rebinding system)
- **Testing needed**: Extensive (key conflicts, save/load, etc.)

## Alternative: Simple Reference
The current implementation (static labels) is perfectly fine for a game that doesn't need rebindable controls. Many games ship with fixed controls, especially arcade-style games like R-Type.
