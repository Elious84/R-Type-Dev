# Game Engine Configuration Guide

This document explains how to configure the game engine using JSON files. The engine requires a configuration file at startup to define game settings and load game objects.

## Launching the Engine

To start the game with specific settings, run the executable binary from the command line using the `-c` flag followed by the path to your main configuration file.

**Format:**

```bash
./engine -c <path_to_config_file> ...
```

**Example:**

```bash
./engine -c config/engine_conf.json
```

-----

## Main Configuration File

The file specified in the launch command acts as the entry point. It tells the engine where to find the objects which will then be loaded to create your game.

**Structure:**

* **entity_config**: A list of paths corresponding to other files that contain object definitions.

You may specify exact file paths or use an asterisk (`*`) to include all files within a folder.

*Note: All other fields will be ignored. Consider them as helpers for you.*

**Example (`engine_conf.json`):**

```json
{
    "name": "Main config file",
    "entity_config": [
        "entities/player.json",
        "entities/enemies.json"
    ]
}
```

**Example using folder selection (`engine_conf_all.json`):**

```json
{
    "name": "Wildcard config file",
    "entity_config": [
        "entities/*"
    ]
}
```

-----

## Entity Definition Files

The files referenced in the `entity_config` section contain the actual game objects. Each file defines a list of "entities." Each entity has a set of "components" that define its appearance, position, and behavior.

**Structure:**

* **entities**: A list of objects.
  * **components**: A collection of properties.

*Note: All other fields will be ignored. Consider them as helpers for you.*

### Common Components

Define the properties of an entity by adding sections under `components`.

* **position**: Sets the starting X and Y coordinates.
  * **x**: float
  * **y**: float
* **proposed_position**: Sets the proposed X and Y coordinates.
  * **x**: float
  * **y**: float
* **velocity**: Sets movement speed.
  * **x**: float
  * **y**: float
* **drawable**: Defines the size and color of the entity.
  * **width**: float
  * **height**: float
  * **r**: unsigned char
  * **g**: unsigned char
  * **b**: unsigned char
  * ***a**: unsigned char*
* **controllable**: Defines if the entity can be controlled by a player's inputs.
* **collision**: Defines if the entity can collide with its collidable environement.
* **rectangular_hitbox**: Defines the physical size for contact detection.
  * **width**: float
  * **height**: float
* **layer**: Defines the entity's layers.
  * **ids**: [int]
* **mask**: Defines the entity's layers with which it can interact (ex: by colliding).
  * **ids**: [int]
* **script**: Links a logic file (`.lua`) to the object, called every frame.
  * **file**: string

**Example (`player.json`):**

```json
{
    "entities": [
        {
            "name": "Player1",
            "components": {
                "position": {"x": 200.0, "y": 300.0},
                "proposed_position": {"x": 200.0, "y": 300.0},
                "velocity": {"x": 0.0, "y": 0.0},
                "drawable": {"width": 50.0, "height": 50.0, "r": 0, "g": 255, "b": 0},
                "controllable": {},
                "collision": {},
                "rectangular_hitbox": {"width": 50, "height": 50},
                "layer": {"ids": [1]},
                "mask": {"ids": [2]},
                "script": {"file" : "player.lua"}
            }
        }
    ]
}
```

To add more objects, append them to the `entities` list within the JSON structure. The engine will load all entities found in all files listed in the main configuration.

*Note: It is possible to directly give a configuration file listing all game entities and their components but it is not recommended.*
