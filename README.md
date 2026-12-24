
# Endless Dungeon

A 2D top-down roguelike bullet-hell game developed using C++/CLI and Windows Forms.

## Project Overview

Endless Dungeon is a final project for the Programming Languages and Applications course.

Players explore a procedurally generated dungeon, fight monsters and bosses, dodge enemy projectiles, collect weapons and supplies, and learn new skills.

The dungeon continuously expands as the player explores, with increasing difficulty across different zones. Permanent character upgrades allow players to become stronger across successive runs.

## Features

### Procedural Dungeon Generation

- Dynamically generated rooms and corridors.
- Endless dungeon exploration without a predefined final stage.
- Four regular room types:
  - Normal rooms
  - Obstacle rooms
  - Trap rooms
  - Treasure rooms
- Dedicated boss rooms.
- Increasing zone levels and enemy difficulty.
- Five distinct zone visual themes.
- Forward exits are locked until regular enemies are defeated, while retreat remains possible.
- Boss rooms do not lock their exits.
- Minimap with fog of war.

### Combat System

- 15 regular monster types.
- Boss battles with various bullet patterns.
- 26 weapons across five weapon tiers.
- Three weapon categories:
  - Melee weapons
  - Ranged weapons
  - Magic weapons
- Weapon inventory and two equipment slots.
- Independent weapon cooldowns.
- HP and SP management.
- Critical hit system.
- Collision detection.
- Temporary invulnerability after taking damage.
- Treasure chests containing weapons and recovery items.

### Skill System

Players gain experience by defeating enemies. Each level-up allows the player to choose one of three randomly offered skills.

#### Active Skills

| Skill | Description |
| --- | --- |
| Earth Wall | Summons a temporary wall that blocks enemy projectiles. |
| Shadow Clone | Creates a clone that the player can teleport back to. |
| Corrosive Trail | Leaves a temporary trail that damages enemies. |

#### Passive Skills

| Skill | Description |
| --- | --- |
| Attack Up | Increases base attack power. |
| Multi-Shot | Increases the number of projectiles fired. |
| Max HP Up | Increases maximum HP. |
| Max SP Up | Increases maximum SP. |

### Permanent Progression

Players can earn permanent upgrade points by exceeding their previous highest level.

The following attributes can be permanently upgraded:

- Maximum HP
- Maximum SP
- Base attack
- Critical hit rate
- Movement speed
- Experience gain

Each attribute can be upgraded up to Level 10.

Player progression is saved locally in `player.dat` and retained between game sessions.


## Game Modes

### Normal Mode

Explore a procedurally generated dungeon, defeat enemies,
collect weapons, learn skills, and earn permanent upgrade
points.

### Demo Mode

A predefined dungeon consisting of 11 rooms, including
the starting room and ten additional rooms across five
zone levels.

- Zone 1: Obstacle room and boss room.
- Zone 2: Trap room and boss room.
- Zone 3: Normal room and boss room.
- Zone 4: Normal room and boss room.
- Zone 5: Normal room and boss room.

Demo Mode provides access to all weapons and skills
without affecting permanent player progression.


## Controls

| Input | Action |
| --- | --- |
| W / A / S / D | Move the player |
| Mouse Movement | Aim |
| Left Mouse Button | Attack |
| Right Mouse Button | Use the selected active skill |
| Mouse Wheel | Switch active skills |
| Tab | Switch equipped weapons |
| Q | Open weapon inventory |
| Esc | Pause or resume the game |
| 1 / 2 / 3 | Select a skill during level-up |
| Mouse Click | Select menu options or skills |

## Development Environment

- Programming Language: C++/CLI
- GUI Framework: Windows Forms
- Development Tool: Microsoft Visual Studio
- Runtime: .NET Framework
- Graphics: System.Drawing / GDI+
- Platform: Microsoft Windows

The game uses an event-driven architecture with a nominal timer interval of 15 ms.

## Project Architecture

### Namespaces

| Namespace | Description |
| --- | --- |
| `CppCLRWinFormsProject` | Main menu and application interface. |
| `EndlessDungeonProject` | Game logic, entities, combat, dungeon generation, skills, and progression. |

### Main Source Files

| File | Responsibility |
| --- | --- |
| `Form1.h` | Main menu |
| `GameForm.h` | Game interface and event handling |
| `GameController.h` | Core game logic and procedural dungeon generation |
| `Room.h` | Room structure, obstacles, traps, and treasure |
| `Player.h` | Player movement, combat, and progression |
| `Monster.h` | Regular monster behavior |
| `Boss.h` | Boss behavior and attack patterns |
| `Weapon.h` | Weapon properties and attack behavior |
| `Bullet.h` | Player projectile behavior |
| `EnemyBullet.h` | Enemy projectile behavior |
| `Skill.h` | Active skills and passive upgrades |
| `CollisionBox.h` | Collision detection |
| `Vector2d.h` | Two-dimensional vector operations |
| `PlayerData.h` | Persistent player data |
| `PlayerUpdateData.h` | Player state changes during each game update |
| `BackpackForm.h` | Weapon inventory and equipment management |
| `UpgradeForm.h` | Permanent character upgrade interface |

### Object-Oriented Programming

The project applies several object-oriented programming concepts:

- Encapsulation
- Inheritance
- Polymorphism
- Abstraction
- Constructor overloading
- Operator overloading
- Virtual functions
- Event-driven programming

These concepts are used to organize game entities, projectile behavior, skill implementations, and game interfaces.

## Installation and Execution

### Requirements

- Microsoft Windows
- Microsoft Visual Studio
- Desktop development with C++ workload
- C++/CLI support
- Compatible .NET Framework targeting pack

### How to Run

1. Clone this repository or download it using **Code > Download ZIP**.
2. Extract the downloaded files if necessary.
3. Open the `.sln` solution file in Visual Studio.
4. Install the required C++/CLI components and .NET Framework targeting pack if they are missing.
5. Ensure that the original `Assets` directory structure is preserved.
6. Build the solution.
7. Press `F5` or `Ctrl + F5` to run the game.
8. Select Start Game, Upgrade, or Demo from the main menu.

### Important Notes

- Do not remove or rename the `Assets` folder.
- The game's working directory must contain the required assets.
- The game automatically creates `player.dat` if no save file exists.
- Personal save files and compiled build outputs are not required in the repository.

## Project Demonstration

YouTube gameplay demonstration:

https://youtu.be/FpLqFfQWJf0


## Documentation

The source code includes Doxygen-compatible comments
describing classes, member variables, functions,
parameters, and return values.

The documentation was generated using Doxygen and
published through GitHub Pages.

The generated documentation includes:

- Namespace references
- Class references
- Class inheritance relationships
- Member functions and variables
- Source code navigation

[Doxygen Documentation](https://rainning22.github.io/Endless-Dungeon_Computer-Programming-and-Application/)



## Future Improvements

- Additional monster and boss types.
- More weapons and skill combinations.
- Additional room types and environmental mechanics.
- Improved enemy AI and pathfinding.
- Further gameplay balancing.
- Sound effects and background music.
- Performance optimization for large dungeons.
- Improved user interface and visual effects.

## Project Members

| Name |
| --- | --- |
| Hong-Jun, Chen |
| Wan-Ting, Chiu |

## Course Information

- Course: Programming Languages and Applications
- Project: Endless Dungeon
- Project Type: Final Project

## References and Acknowledgments

This project was inspired by the following games:

- Soul Knight — ChillyRoom, 2017.
- The Binding of Isaac — Edmund McMillen, 2011.

## Game Assets

- Dungeon tiles and sprite assets:
  [Dungeon Tileset II by 0x72](https://0x72.itch.io/dungeontileset-ii)
- Additional graphical assets were generated using ChatGPT.

Third-party assets remain subject to their respective licenses.
