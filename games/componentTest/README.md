# Component Test - Visual Showcase

This is a comprehensive visual test configuration for the R-Type ECS engine that displays all drawable and visual components.

## Running the Test

From the project root directory:

```bash
cd build
./bin/engine -c ../games/componentTest/component_test_config.json
```

## What's Tested

The showcase is organized into the following sections:

### 1. BASIC SHAPES
- **Drawable** - Basic colored rectangle component
- **Rectangle (Filled)** - Solid filled rectangles via shape_renderer
- **Rectangle (Outline)** - Outlined rectangles with customizable thickness
- **Circle (Filled)** - Solid circles
- **Circle (Outline)** - Circle outlines with thickness
- **Triangle (Filled)** - Solid triangular shapes
- **Triangle (Outline)** - Triangle outlines
- **Line** - Straight lines with thickness

### 2. HITBOXES & COLLISION
- **Rectangular Hitbox** - Shows rectangular collision bounds with visual outline
- **Circular Hitbox** - Shows circular collision bounds (NEW component)
- **Combined Shape + Hitbox** - Demonstrates visual shape with hitbox overlay

### 3. SPRITES & BACKGROUNDS
- **Sprite** - Static sprite rendering using level1bg.png
- **Scrolling Background** - Auto-scrolling background with configurable speed

### 4. TRANSFORMS
- **Normal** - Base transform without modifications
- **Rotated 45deg** - Rotation transform demonstration
- **Scaled 1.5x** - Scale transform demonstration
- **Rot + Scale** - Combined rotation and scaling

### 5. TEXT RENDERING
- **White Text (Default)** - Standard white text
- **Colored Text** - Custom colored text
- **Large Size** - Large font size demonstration
- **Small Text** - Small font size demonstration

### 6. UI COMPONENTS
- **UI Panel** - Background panels with transparency
- **UI Label** - Text labels for UI
- **UI Button** - Interactive button components
- **UI Slider** - Slider control with min/max/value
- Multiple panels showing complex UI composition

### 7. COMPLEX COMPOSITIONS
- **Multi-Layer Entity** - Multiple overlapping circles demonstrating layering
- **Health Bar Demo** - Functional health bar with background, fill, and text label

## Component Coverage

All drawable components from ComponentFactory are tested:
- position
- drawable
- shape_renderer (rectangle, circle, line, triangle - both filled and outline)
- text_renderer
- sprite
- scrolling_background
- transform2d (rotation, scale)
- ui_button
- ui_label
- ui_slider
- ui_panel
- circular_hitbox (NEW - with visual representation)
- rectangular_hitbox (with visual representation)

## Layout

The showcase uses a 1080x1000+ pixel layout with organized sections:
- Title at top (y: 20)
- Basic shapes (y: 80-220)
- Hitboxes (y: 250-420)
- Sprites/Transforms (y: 430-580)
- Text (y: 600-690)
- UI Components (y: 720-950)
- Footer (y: 970)

## Expected Behavior

When running this test:
1. You should see a golden title "R-Type ECS Component Showcase" at the top
2. All section headers appear in light blue
3. Each component type is labeled with gray text
4. Shapes appear in various colors to distinguish them
5. The scrolling background should animate horizontally
6. UI panels should show semi-transparency
7. All text should be clearly readable
8. Transforms should show rotation and scaling effects
9. Hitboxes should be visualized with semi-transparent outlines

## Purpose

This configuration serves as:
- Visual regression testing for the rendering systems
- Component showcase for developers
- Reference for component composition patterns
- Verification that all drawable components are working correctly
