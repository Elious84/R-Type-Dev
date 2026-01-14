#!/usr/bin/env python3
"""
Script to generate wall entities from red areas in level1bg.png
Splits complex red shapes into rectangular wall segments.
"""

import json
from PIL import Image, ImageDraw
import numpy as np

# Configuration
IMAGE_PATH = "games/rtype/assets/level1bg.png"
OUTPUT_PATH = "games/rtype/entity_files/walls_level1.json"
DEBUG_OUTPUT = "games/rtype/assets/level1bg_debug.png"
SCALE = 3.125  # Same scale as background

# Minimum wall size (in original pixels)
MIN_WALL_WIDTH = 3
MIN_WALL_HEIGHT = 3

def find_rectangular_regions(image):
    """Find red regions and split them into rectangles using row-based analysis"""
    img_array = np.array(image)
    height, width = img_array.shape[:2]

    r, g, b = img_array[:,:,0], img_array[:,:,1], img_array[:,:,2]
    red_mask = (r == 255) & (g == 0) & (b == 0)

    regions = []
    processed = np.zeros_like(red_mask, dtype=bool)

    # Scan each row for red segments
    for y in range(height):
        x = 0
        while x < width:
            if red_mask[y, x] and not processed[y, x]:
                # Found start of a red segment
                start_x = x
                # Find end of this horizontal segment
                while x < width and red_mask[y, x]:
                    x += 1
                end_x = x
                seg_width = end_x - start_x

                if seg_width >= MIN_WALL_WIDTH:
                    # Extend downward to find rectangle height
                    start_y = y
                    end_y = y + 1

                    # Check how far down this segment extends with same width
                    while end_y < height:
                        # Check if the row below has the same red segment
                        row_matches = True
                        for check_x in range(start_x, end_x):
                            if not red_mask[end_y, check_x] or processed[end_y, check_x]:
                                row_matches = False
                                break
                        # Also check that segment doesn't extend beyond
                        if row_matches:
                            # Check left boundary
                            if start_x > 0 and red_mask[end_y, start_x - 1] and not processed[end_y, start_x - 1]:
                                row_matches = False
                            # Check right boundary
                            if end_x < width and red_mask[end_y, end_x] and not processed[end_y, end_x]:
                                row_matches = False

                        if row_matches:
                            end_y += 1
                        else:
                            break

                    seg_height = end_y - start_y

                    if seg_height >= MIN_WALL_HEIGHT:
                        # Mark as processed
                        for py in range(start_y, end_y):
                            for px in range(start_x, end_x):
                                processed[py, px] = True

                        regions.append({
                            'x': start_x,
                            'y': start_y,
                            'width': seg_width,
                            'height': seg_height
                        })
            else:
                x += 1

    return regions

def merge_adjacent_regions(regions, gap_threshold=2):
    """Merge regions that are adjacent or very close"""
    if not regions:
        return regions

    merged = True
    while merged:
        merged = False
        new_regions = []
        used = set()

        for i, r1 in enumerate(regions):
            if i in used:
                continue

            current = dict(r1)

            for j, r2 in enumerate(regions):
                if j <= i or j in used:
                    continue

                # Check if regions can be merged (same X range, adjacent Y)
                if (current['x'] == r2['x'] and
                    current['width'] == r2['width'] and
                    abs((current['y'] + current['height']) - r2['y']) <= gap_threshold):
                    # Merge vertically
                    new_height = (r2['y'] + r2['height']) - current['y']
                    current['height'] = new_height
                    used.add(j)
                    merged = True

                # Check if regions can be merged (same Y range, adjacent X)
                elif (current['y'] == r2['y'] and
                      current['height'] == r2['height'] and
                      abs((current['x'] + current['width']) - r2['x']) <= gap_threshold):
                    # Merge horizontally
                    new_width = (r2['x'] + r2['width']) - current['x']
                    current['width'] = new_width
                    used.add(j)
                    merged = True

            new_regions.append(current)

        regions = new_regions

    return regions

def generate_wall_entities(regions):
    """Generate JSON entities from regions"""
    entities = []
    # Background scrollSpeedX is 50.0 in texture coords, scaled by 3.125 = 156.25 screen pixels/sec
    wall_speed = 50.0 * SCALE

    for i, region in enumerate(regions):
        scaled_x = region['x'] * SCALE
        scaled_y = region['y'] * SCALE
        scaled_width = region['width'] * SCALE
        scaled_height = region['height'] * SCALE

        entity = {
            "name": f"Wall_{i+1}",
            "components": {
                "position": {"x": scaled_x, "y": scaled_y},
                "proposed_position": {"x": scaled_x, "y": scaled_y},
                "velocity": {"x": -wall_speed, "y": 0.0},
                "rectangular_hitbox": {
                    "width": scaled_width,
                    "height": scaled_height
                },
                "layer": {"ids": [2]}
            }
        }
        entities.append(entity)

    return {"entities": entities}

def main():
    print(f"Loading image: {IMAGE_PATH}")
    image = Image.open(IMAGE_PATH).convert('RGBA')
    print(f"Image size: {image.width} x {image.height}")

    print("Detecting red regions...")
    regions = find_rectangular_regions(image)
    print(f"Found {len(regions)} initial regions")

    print("Merging adjacent regions...")
    regions = merge_adjacent_regions(regions)
    print(f"After merging: {len(regions)} wall regions")

    # Sort by position for cleaner output
    regions.sort(key=lambda r: (r['y'], r['x']))

    for i, r in enumerate(regions):
        print(f"  Wall_{i+1}: pos({r['x']}, {r['y']}) size({r['width']}x{r['height']})")

    # Generate debug image
    print(f"\nGenerating debug image: {DEBUG_OUTPUT}")
    debug_img = image.copy()
    draw = ImageDraw.Draw(debug_img)
    for i, r in enumerate(regions):
        color = (0, 255, 0, 255) if i % 2 == 0 else (0, 255, 255, 255)
        draw.rectangle(
            [r['x'], r['y'], r['x'] + r['width'] - 1, r['y'] + r['height'] - 1],
            outline=color,
            width=1
        )
    debug_img.save(DEBUG_OUTPUT)

    print(f"\nGenerating entities with scale {SCALE}...")
    output = generate_wall_entities(regions)

    with open(OUTPUT_PATH, 'w') as f:
        json.dump(output, f, indent=4)

    print(f"Saved to: {OUTPUT_PATH}")
    print(f"\nCheck {DEBUG_OUTPUT} to verify wall placement!")

if __name__ == "__main__":
    main()
