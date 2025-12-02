# UI Menu & Input Control Test Guide

## Overview

The `ui_test` executable is a comprehensive demonstration of all UI menu and input control features in the ECS engine.

## Building

```bash
cd engine
mkdir -p build
cd build
cmake ..
make ui_test
```

## Running

```bash
./ui_test
```

## Features Demonstrated

### 1. Main Menu
- **Play Button**: Starts the game (switches to gameplay state)
- **Settings Button**: Opens settings page
- **Quit Button**: Exits the application

### 2. Settings Page
Complete settings interface with:
- **Audio Controls**:
  - Master Volume slider (0-100)
  - Music Volume slider (0-100)
  - SFX Volume slider (0-100)
- **Graphics Options**:
  - Fullscreen toggle
  - VSync toggle
  - Show FPS toggle
- **Apply Button**: Prints current settings to console
- **Back Button**: Returns to main menu

### 3. Pause Menu
Accessible during gameplay:
- **Resume Button**: Returns to game
- **Settings Button**: Opens settings from pause
- **Main Menu Button**: Returns to main menu

### 4. Gameplay State
Simple game simulation showing:
- Visual elements (circle and rectangle)
- Instructions for pausing
- Quick save hint

## Input Methods

### Mouse Control
- **Click**: Activate buttons, drag sliders, toggle switches
- **Hover**: Visual feedback (cursor changes, button highlights)

### Keyboard Navigation
- **TAB**: Navigate to next UI element
- **SHIFT+TAB**: Navigate to previous UI element
- **Arrow Keys**: Navigate up/down/left/right
- **ENTER** or **SPACE**: Activate focused button
- **ESC**: Context-aware back/pause

### Hotkeys
- **F1**: Show help (prints controls to console)
- **Ctrl+S**: Quick save (demo)
- **ESC**: Pause game / Go back / Resume

### Gamepad Support (if connected)
- **D-Pad**: Navigate UI
- **A Button**: Confirm/Select
- **B Button**: Back/Cancel
- **Start**: Pause

## Visual Feedback

### Focus Indicators
- **Yellow border**: Shows which button has keyboard focus
- **Yellow arrows**: Point to focused button (> and <)

### Cursor Changes
- **Default arrow**: Normal cursor
- **Pointing hand**: Hovering over clickable button
- **I-beam**: Text input fields (future)

### Button States
- **Normal**: Default color
- **Hover**: Lighter color when mouse over
- **Pressed**: Darker color when clicked
- **Focused**: Yellow border when selected via keyboard

## Status Display

### Top Bar
- **Current State**: Shows MAIN_MENU, SETTINGS, PLAYING, or PAUSED
- **F1 Help**: Reminder for help hotkey

### Bottom Bar
- **FPS Counter**: Shows current FPS (toggleable in settings)
- **Input Hints**: Shows available controls for current state

## Testing Checklist

### Mouse Interaction
- [ ] Click all buttons
- [ ] Drag all sliders
- [ ] Toggle all switches
- [ ] Hover effects work
- [ ] Cursor changes on hover

### Keyboard Navigation
- [ ] Tab through all buttons
- [ ] Arrow key navigation works
- [ ] Enter activates focused button
- [ ] Space activates focused button
- [ ] Focus indicator visible

### Hotkeys
- [ ] F1 shows help
- [ ] Ctrl+S triggers save
- [ ] ESC pauses game
- [ ] ESC resumes from pause
- [ ] ESC goes back from settings

### State Transitions
- [ ] Main Menu → Play → Gameplay
- [ ] Gameplay → ESC → Pause
- [ ] Pause → Resume → Gameplay
- [ ] Pause → Main Menu → Main Menu
- [ ] Main Menu → Settings → Settings
- [ ] Settings → Back → Main Menu
- [ ] Pause → Settings → Settings

### Settings Functionality
- [ ] All sliders update values
- [ ] All toggles switch states
- [ ] Apply button prints settings
- [ ] Values persist during session

### Visual Polish
- [ ] Focus indicators appear
- [ ] Cursor changes appropriately
- [ ] Button colors change on interaction
- [ ] Smooth transitions
- [ ] No visual glitches

## Console Output

The test prints useful information to console:
- Button clicks
- State transitions
- Settings changes
- Hotkey activations
- Help text

Watch the console to verify all interactions are working correctly.

## Common Issues

### Build Errors
- Ensure raylib is installed
- Check CMake version (3.10+)
- Verify C++17 support

### Runtime Issues
- If window doesn't appear, check graphics drivers
- If input doesn't work, ensure window has focus
- If gamepad doesn't work, check if controller is connected

## Code Structure

The test demonstrates:
- **Component Registration**: All UI components registered
- **System Registration**: All UI systems added
- **Entity Creation**: Multiple pages with many entities
- **Callback Usage**: onClick, onValueChanged, onToggle, onPressed
- **State Management**: GameState enum with transitions
- **Visibility Management**: Show/hide entities per page
- **Input Context**: Switching between gameplay and UI contexts

## Next Steps

After testing, you can:
1. Integrate UI system into your main game
2. Create custom pages for your game's needs
3. Add more UI components (text input, dropdowns, etc.)
4. Customize visual styling
5. Add animations and transitions
6. Implement save/load for settings

## Performance Notes

- All UI systems run every frame
- Interaction systems only process visible elements
- Focus navigation only processes focusable elements
- Rendering is sorted by z-index for proper layering

The test should run at 60 FPS with no performance issues.
