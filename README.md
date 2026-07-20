# 🎮 Tetris

A C++ implementation of the classic Tetris game using SFML. The project features real-time falling tetromino gameplay with movement, rotation, collision detection, piece locking, line clearing, progressive difficulty, and background music.

---

# ✨ Features

## Core Gameplay

- 10x20 Tetris board
- 7 standard tetromino shapes
- Random piece generation
- Real-time falling mechanics
- Left and right movement
- Soft drop functionality
- Clockwise and counterclockwise rotation
- Collision detection
- Piece locking system
- Completed line detection and clearing
- Automatic row shifting after line removal
- Increasing fall speed based on cleared lines
- Game-over detection

## Controls

| Action | Key |
|--------|-----|
| Move Left | Left Arrow |
| Move Right | Right Arrow |
| Soft Drop | Down Arrow |
| Rotate Clockwise | X |
| Rotate Counterclockwise | Z |
| Exit Game | Window Close Button |

---

# 📌 Project Overview

This project is a desktop Tetris game developed in C++ using the SFML multimedia library.

The goal of this project was to implement the fundamental concepts behind a falling-block game:

- Real-time game loops
- User input handling
- Collision detection
- Grid-based state management
- Piece movement and rotation
- Rendering systems
- Audio integration

The game provides a playable Tetris experience where users control falling tetrominoes, clear lines, and survive as the falling speed gradually increases.

---

# 🛠️ Technology Stack

## Programming Language

- C++

## Libraries

- SFML
  - Graphics
  - Window
  - Audio
  - System

## Development Environment

- Visual Studio
- MSVC Compiler (v143)
- Windows x64 build configuration

## External Dependencies

- SFML library included inside repository

---

# 🏗️ Architecture

The project follows a simple single-file game architecture.

The complete implementation exists inside:

    tetris.cpp

The application consists of the following systems:

    Main Application
            |
            v
    Initialization
            |
            v
    Main Game Loop
            |
    --------------------------------
    |              |               |
    v              v               v
    Input        Game Update     Rendering
    Handling     Logic           System
                    |
                    v
            Collision Detection
                    |
                    v
              Board Update
                    |
                    v
              Line Clearing
                    |
                    v
          Difficulty Progression

---

# 📁 Project Structure

    Tetris/
    |
    ├── Tetris.sln
    ├── .gitignore
    |
    ├── sfml/
    │   ├── include/
    │   ├── lib/
    │   └── bin/
    |
    ├── Tetris/
    │   |
    │   ├── tetris.cpp
    │   ├── music.ogg
    │   ├── Tetris.vcxproj
    │   ├── Tetris.vcxproj.filters
    │   └── Tetris.vcxproj.user
    |
    └── x64/

---

# 📌 Important Files

## tetris.cpp

Contains the complete game implementation:

- Game initialization
- Tetromino definitions
- Board management
- Collision detection
- Rotation logic
- Line clearing
- Rendering
- User input handling
- Game loop

## music.ogg

Background music played during gameplay.

## Tetris.vcxproj

Visual Studio project configuration containing:

- Compiler settings
- SFML linking configuration
- Build settings

---

# 🎮 Game Logic

## Board System

The game board is represented using:

    int grid[20][10];

The board stores:

- Placed blocks
- Collision information
- Rendering data

The grid acts as the main source of truth for the current game state.

---

# 🧱 Tetromino System

Tetromino pieces are stored using:

    int tetromino[7][4][4];

The game contains the seven classic Tetris pieces:

- I
- O
- T
- S
- Z
- J
- L

Each piece is represented as a 4x4 matrix.

---

# 🔄 Movement System

Player movement works by updating the active piece position.

Implemented:

- Move left
- Move right
- Soft drop

Movement flow:

1. Calculate new position
2. Check collision
3. Apply movement if valid
4. Restore previous position if invalid

---

# 🔁 Rotation System

The game supports:

- Clockwise rotation
- Counterclockwise rotation

Rotation process:

1. Copy current piece state
2. Apply rotation transformation
3. Check collision
4. Keep rotation if valid
5. Restore original state if invalid

The project does not implement advanced wall-kick rotation.

---

# 💥 Collision Detection

Collision detection checks:

- Board boundaries
- Existing placed blocks
- Bottom collision

When a piece can no longer move:

1. The piece is locked into the board
2. Completed lines are checked
3. A new piece is generated

---

# 🧹 Line Clearing

The game checks every row for completion.

When a row is full:

1. Remove the completed row
2. Shift rows above downward
3. Reset the top row

The project tracks the total number of cleared lines.

---

# 📈 Difficulty Progression

The falling speed increases as the player clears lines.

Current implementation:

- Every 5 cleared lines:
  - Falling speed increases

This creates progressive difficulty during gameplay.

---

# 🎨 Rendering System

Implemented using SFML.

The renderer draws:

- Game board
- Grid cells
- Active falling tetromino
- Locked blocks

Each tetromino has its own color representation.

Additional graphics:

- Grid outlines
- Game window
- Real-time frame updates

---

# 🔊 Audio System

Implemented:

- Background music playback using SFML Music

Audio asset:

    music.ogg

Current limitation:

- Music path is hardcoded and should be converted into a relative resource path.

---

# 📊 Data Structures Used

## Board Array

    int grid[20][10];

Purpose:

- Store board state
- Detect collisions
- Render blocks


## Tetromino Array

    int tetromino[7][4][4];

Purpose:

- Store all piece shapes


## SFML Objects

Used objects:

- sf::RenderWindow
- sf::RectangleShape
- sf::Music
- sf::Clock

Purpose:

- Rendering
- Timing
- Audio
- Window handling

---

# 🔄 Program Flow

## Startup Flow

    Initialize random generator
            |
            v
    Load background music
            |
            v
    Create SFML window
            |
            v
    Initialize board
            |
            v
    Spawn first tetromino
            |
            v
    Start game loop


## Main Game Loop

    Receive Input
            |
            v
    Update Piece Position
            |
            v
    Check Collision
            |
            v
    Lock Piece If Needed
            |
            v
    Clear Completed Lines
            |
            v
    Increase Speed
            |
            v
    Render Frame
            |
            v
    Repeat

---

# ⚠️ Error Handling

Implemented:

- SFML music loading validation
- Collision rollback
- Boundary checking
- Game-over detection

Missing:

- Exception handling system
- Asset validation
- Portable resource management
- Runtime dependency checks

---

# 🚀 Setup Instructions

## Requirements

- Windows
- Visual Studio
- C++ Desktop Development workload
- SFML libraries

---

## Clone Repository

    git clone https://github.com/Ha-ziq/Tetris.git

---

## Open Project

Open:

    Tetris.sln

using Visual Studio.

---

## Build

Use:

    Build Solution

Configuration:

    x64
    Debug / Release

---

## Run

Run the generated executable.

Ensure:

- SFML DLL files are available
- music.ogg exists in the expected location

---

# 📌 Current Project Status

## Classification

Learning Project / Gameplay Prototype

## Implemented

✅ Complete playable Tetris loop  
✅ Tetromino movement  
✅ Rotation system  
✅ Collision handling  
✅ Line clearing  
✅ Speed progression  
✅ Rendering system  
✅ Background music  

## Missing

❌ Score system  
❌ Pause system  
❌ Restart functionality  
❌ Main menu  
❌ Game-over screen UI  
❌ Next piece preview  
❌ Hold piece system  
❌ Persistent high scores  

---

# ⚠️ Limitations

- Single-file implementation
- Hardcoded asset paths
- No modular game architecture
- No score calculation system
- No save/high-score system
- Uses rand() for piece generation
- No 7-bag randomizer
- No wall-kick rotation
- No UI screens
- No automated tests

---

# 🚧 Future Improvements

## Architecture Improvements

Refactor into separate modules:

    src/
    ├── Game/
    ├── Board/
    ├── Piece/
    ├── Renderer/
    ├── Audio/
    └── Input/

## Gameplay Improvements

Add:

- Score system
- Levels
- Hard drop
- Hold piece
- Next piece preview
- Pause menu
- Restart option
- Better randomizer

## Technical Improvements

Add:

- Relative asset loading
- CMake support
- Cross-platform support
- Automated testing
- Improved memory/resource management

---

# 📜 README Summary

## Project Description

A C++ SFML-based Tetris implementation featuring real-time falling blocks, movement, rotation, collision detection, line clearing, difficulty progression, and audio playback.

## Main Features

- Classic Tetris gameplay
- 10x20 board system
- Seven tetromino pieces
- Real-time input handling
- Collision-based movement
- Line clearing mechanics
- Increasing difficulty
- SFML rendering and audio

## Architecture Summary

A single-file C++ game architecture where the main loop handles input, game updates, collision detection, board updates, and rendering. The game state is stored using fixed-size arrays and SFML objects manage graphics, timing, and audio.

## Technologies

- C++
- SFML
- Visual Studio
- MSVC

## Future Improvements

Modular architecture, improved gameplay systems, better UI, portable asset management, and enhanced build support.
