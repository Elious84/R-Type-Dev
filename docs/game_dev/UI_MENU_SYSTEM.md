# UI Menu System Documentation

This document explains the UI menu system in the R-Type engine, including how to create menus, buttons, labels, sliders, and manage menu navigation through JSON configuration.

## Table of Contents

1. [Overview](#overview)
2. [Architecture](#architecture)
3. [Menu States](#menu-states)
4. [UI Components](#ui-components)
5. [JSON Configuration](#json-configuration)
6. [Button Actions](#button-actions)
7. [Volume Sliders](#volume-sliders)
8. [Complete Example](#complete-example)

---

## Overview

The UI menu system is built on the ECS (Entity-Component-System) architecture. Menus are defined as entities with UI components in JSON files. The system handles:

- **Pause menu** triggered by the `P` key
- **Menu navigation** with mouse and keyboard (ESC to go back)
- **Button interactions** (hover, click, focus)
- **Slider controls** for volume settings
- **Automatic visibility** based on current menu state

---

## Architecture

### Components

| Component | Description |
|-----------|-------------|
| `pause_state` | Singleton that tracks if game is paused and which menu is active |
| `ui_menu_tag` | Tags an entity to belong to a specific menu (controls visibility) |
| `ui_panel` | Background panel container |
| `ui_button` | Clickable button element |
| `ui_label` | Text label |
| `ui_slider` | Draggable slider for value adjustment |
| `ui_button_action` | Defines what action a button performs |
| `ui_slider_binding` | Binds a slider to audio volume control |
| `ui_focus` | Tracks keyboard/gamepad focus for navigation |

### Systems

| System | Description |
|--------|-------------|
| `pause_input_system` | Detects P key and ESC, toggles pause state |
| `ui_menu_visibility_system` | Shows/hides UI elements based on current menu |
| `ui_button_interaction_system` | Handles mouse hover and click on buttons |
| `ui_button_action_system` | Triggers actions when buttons are clicked |
| `ui_slider_interaction_system` | Handles slider dragging |
| `ui_slider_binding_system` | Syncs sliders with audio mixer |
| `pause_overlay_render_system` | Draws semi-transparent overlay when paused |
| `render_all_ui` | Renders all UI elements in correct z-order |

---

## Menu States

The `MenuState` enum defines available menu screens:

| Value | ID | Description |
|-------|-----|-------------|
| `HIDDEN` | 0 | No menu visible (gameplay) |
| `PAUSE_MAIN` | 1 | Main pause menu |
| `SETTINGS` | 2 | Settings submenu |
| `SETTINGS_SOUND` | 3 | Sound settings |
| `SETTINGS_CONTROLS` | 4 | Controls display |

### Navigation Flow

```
GAMEPLAY (HIDDEN)
    │
    ▼ [P key]
PAUSE_MAIN (1)
    │
    ├── Resume → HIDDEN
    ├── Settings → SETTINGS (2)
    │       │
    │       ├── Sound → SETTINGS_SOUND (3)
    │       │       └── Back → SETTINGS
    │       ├── Controls → SETTINGS_CONTROLS (4)
    │       │       └── Back → SETTINGS
    │       └── Back → PAUSE_MAIN
    │
    └── Quit → Exit game
```

---

## UI Components

### ui_panel

Background container for UI elements.

```json
"ui_panel": {
    "x": 250,
    "y": 150,
    "width": 300,
    "height": 300,
    "bgR": 30,
    "bgG": 30,
    "bgB": 50,
    "bgA": 230
}
```

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| `x` | float | **required** | X position |
| `y` | float | **required** | Y position |
| `width` | float | **required** | Panel width |
| `height` | float | **required** | Panel height |
| `bgR` | int | 30 | Background red (0-255) |
| `bgG` | int | 30 | Background green (0-255) |
| `bgB` | int | 30 | Background blue (0-255) |
| `bgA` | int | 200 | Background alpha (0-255) |

---

### ui_button

Clickable button with text.

```json
"ui_button": {
    "x": 300,
    "y": 240,
    "width": 200,
    "height": 40,
    "text": "Resume"
}
```

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| `x` | float | **required** | X position |
| `y` | float | **required** | Y position |
| `width` | float | **required** | Button width |
| `height` | float | **required** | Button height |
| `text` | string | "Button" | Button label text |

**Visual States:**
- **Normal**: Dark gray background
- **Hover**: Lighter gray background
- **Pressed**: Darker gray background
- **Focused**: Yellow border (keyboard navigation)

---

### ui_label

Static text display.

```json
"ui_label": {
    "x": 340,
    "y": 170,
    "text": "PAUSED",
    "fontSize": 36,
    "r": 255,
    "g": 200,
    "b": 100,
    "a": 255
}
```

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| `x` | float | **required** | X position |
| `y` | float | **required** | Y position |
| `text` | string | **required** | Label text |
| `fontSize` | int | 20 | Font size in pixels |
| `r` | int | 255 | Text red (0-255) |
| `g` | int | 255 | Text green (0-255) |
| `b` | int | 255 | Text blue (0-255) |
| `a` | int | 255 | Text alpha (0-255) |

---

### ui_slider

Draggable slider for value adjustment.

```json
"ui_slider": {
    "x": 250,
    "y": 220,
    "width": 300,
    "height": 20,
    "min": 0,
    "max": 100,
    "value": 100
}
```

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| `x` | float | **required** | X position |
| `y` | float | **required** | Y position |
| `width` | float | **required** | Slider width |
| `height` | float | **required** | Slider height |
| `min` | float | 0 | Minimum value |
| `max` | float | 100 | Maximum value |
| `value` | float | 50 | Initial value |

---

### ui_menu_tag

**Required** - Tags an entity to belong to a specific menu. Controls automatic visibility.

```json
"ui_menu_tag": {
    "menu": 1,
    "zIndex": 100
}
```

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| `menu` | int | 0 | Menu state ID (see [Menu States](#menu-states)) |
| `zIndex` | int | 0 | Rendering order (higher = on top) |

**z-Index Guidelines:**
- Panels: 100
- Labels/titles: 101
- Buttons/sliders: 102

---

### ui_focus

Enables keyboard/gamepad navigation between buttons.

```json
"ui_focus": {
    "hasFocus": true,
    "tabIndex": 0
}
```

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| `hasFocus` | bool | false | Initially focused |
| `tabIndex` | int | 0 | Tab navigation order (lower = first) |

---

## Button Actions

The `ui_button_action` component defines what happens when a button is clicked.

```json
"ui_button_action": {
    "action": "resume"
}
```

### Built-in Actions

| Action ID | Description |
|-----------|-------------|
| `resume` | Unpause the game, hide menu |
| `settings` | Navigate to Settings menu |
| `sound` | Navigate to Sound Settings |
| `controls` | Navigate to Controls display |
| `back` | Go back to previous menu |
| `quit` | Exit the game |

---

## Volume Sliders

The `ui_slider_binding` component binds a slider to audio volume.

```json
"ui_slider_binding": {
    "binding": "master"
}
```

### Binding Types

| Binding | Description |
|---------|-------------|
| `master` | Master volume (affects all audio) |
| `music` | Music volume |
| `sfx` | Sound effects volume |
| `custom` | Custom binding (use `customId`) |

**Note:** Requires an `audio_mixer` entity in your config:

```json
{
    "name": "AudioMixer",
    "components": {
        "audio_mixer": {
            "masterVolume": 1.0,
            "musicVolume": 0.7,
            "sfxVolume": 0.8
        }
    }
}
```

---

## JSON Configuration

### Pause State Manager

**Required** - One entity must have the `pause_state` component:

```json
{
    "name": "PauseStateManager",
    "components": {
        "pause_state": {}
    }
}
```

### Creating a Menu Entity

Every UI entity needs:
1. A UI component (`ui_panel`, `ui_button`, `ui_label`, or `ui_slider`)
2. A `ui_menu_tag` to control visibility

**Example button:**

```json
{
    "name": "MyButton",
    "components": {
        "ui_button": {
            "x": 300, "y": 200,
            "width": 200, "height": 40,
            "text": "Click Me"
        },
        "ui_button_action": {"action": "resume"},
        "ui_menu_tag": {"menu": 1, "zIndex": 102},
        "ui_focus": {"hasFocus": false, "tabIndex": 0}
    }
}
```

---

## Complete Example

Here's a minimal pause menu with two buttons:

```json
{
    "entities": [
        {
            "name": "PauseStateManager",
            "components": {
                "pause_state": {}
            }
        },
        {
            "name": "PausePanel",
            "components": {
                "ui_panel": {
                    "x": 250, "y": 200,
                    "width": 300, "height": 200,
                    "bgR": 30, "bgG": 30, "bgB": 50, "bgA": 230
                },
                "ui_menu_tag": {"menu": 1, "zIndex": 100}
            }
        },
        {
            "name": "PauseTitle",
            "components": {
                "ui_label": {
                    "x": 340, "y": 220,
                    "text": "PAUSED",
                    "fontSize": 32,
                    "r": 255, "g": 200, "b": 100, "a": 255
                },
                "ui_menu_tag": {"menu": 1, "zIndex": 101}
            }
        },
        {
            "name": "ResumeButton",
            "components": {
                "ui_button": {
                    "x": 300, "y": 280,
                    "width": 200, "height": 40,
                    "text": "Resume"
                },
                "ui_button_action": {"action": "resume"},
                "ui_menu_tag": {"menu": 1, "zIndex": 102},
                "ui_focus": {"hasFocus": true, "tabIndex": 0}
            }
        },
        {
            "name": "QuitButton",
            "components": {
                "ui_button": {
                    "x": 300, "y": 340,
                    "width": 200, "height": 40,
                    "text": "Quit"
                },
                "ui_button_action": {"action": "quit"},
                "ui_menu_tag": {"menu": 1, "zIndex": 102},
                "ui_focus": {"hasFocus": false, "tabIndex": 1}
            }
        }
    ]
}
```

---

## Controls

| Key | Action |
|-----|--------|
| `P` | Toggle pause menu |
| `ESC` | Go back / Close menu |
| `Mouse Click` | Interact with buttons/sliders |

---

## Tips

1. **z-Index ordering**: Use consistent z-index values (100 for panels, 101 for labels, 102 for interactive elements)

2. **Tab order**: Use `tabIndex` to define keyboard navigation order within each menu

3. **First focus**: Set `"hasFocus": true` on the first button of each menu

4. **Separate tab ranges**: Use different tab index ranges for different menus (0-9 for menu 1, 10-19 for menu 2, etc.)

5. **Back buttons**: Always provide a "Back" button with `"action": "back"` for submenus

6. **Audio mixer**: Create one `audio_mixer` entity for volume sliders to work

---

## File Locations

- Components: `engine/components/include/ui_menu.hpp`, `ui_pause_menu.hpp`, `ui_input.hpp`
- Systems: `engine/systems/src/ui_menu_sys.cpp`, `ui_pause_menu_sys.cpp`
- Example: `games/rtype/entity_files/pause_menu.json`
