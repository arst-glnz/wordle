# Wordle (Qt)

## Project Overview

This is a desktop implementation of the Wordle game built using the Qt framework and C++.
The player attempts to guess a hidden 4-letter word within a limited number of attempts. After each guess, the application provides feedback on correctly placed and misplaced letters.
The game also includes a scoring system and a local score history.

---

## Features

- 4-letter word guessing gameplay
- Letter feedback system (correct position / wrong position)
- Score system based on number of attempts
- Multiple rounds per session
- Local score history storage
- Simple UI built with Qt Widgets

---

## Game Logic

The game is managed by `GameEngine`, which handles:

- generation of secret words (`WordProvider`)
- processing user guesses
- scoring logic
- game state transitions (active / waiting / game over)

### Scoring system

Points are calculated based on number of attempts:
- 1 attempt → 5 points
- 2 attempts → 4 points
- 3 attempts → 3 points
- 4 attempts → 2 points
- 5 attempts → 1 point

---

## Architecture

The project follows a simple MVC-like separation using Qt's signal-slot system.

### Core components

#### GameEngine
Responsible for game logic:

- validating guesses
- comparing input with secret word
- calculating score
- managing game state

#### WordProvider
Provides random 4-letter words for gameplay.

- stores word list
- selects random word using `QRandomGenerator`
- validates word format

#### ScoreRecorder
Handles persistent score storage:

- saves scores to a local file
- loads previous results on startup
- keeps scores sorted in descending order

#### MainWindow
Handles UI and user interaction:

- connects UI events to game engine
- displays game output
- manages navigation between game and records screens
- updates UI state based on game status

---

## Data Flow

1. User enters a word in the input field
2. `MainWindow` sends input to `GameEngine`
3. `GameEngine` processes the guess:
   - compares it with secret word
   - generates feedback
   - updates attempts and score
4. Results are emitted via Qt signals
5. `MainWindow` receives signals and updates UI
6. On game end, score is saved via `ScoreRecorder`

---

## Technologies Used

- C++
- Qt 5/6 (Widgets)
- Qt Designer (.ui forms)
- QFile / QTextStream (file storage)
- QRandomGenerator (random word selection)
- Qt signal-slot mechanism

---

## Project Structure

GameEngine — core game logic
WordProvider — word generation and validation
ScoreRecorder — score persistence
MainWindow — UI controller
main.cpp — application entry point
mainwindow.ui — UI layout


---

## Build & Run

### Using Qt Creator

1. Open the project in Qt Creator
2. Open the `.pro` file
3. Configure build kit (Qt Desktop)
4. Build the project
5. Run the application

---

## Game Rules

- The player must guess a 4-letter hidden word
- Each guess must be valid
- After each attempt:
  - correct letters in correct position are shown
  - correct letters in wrong position are indicated
- Game ends after:
  - correct guess, or
  - exhausting attempts

---

## Possible Improvements

- Add difficulty levels (word length variation)
- Expand word dictionary
- Improve UI with animations
- Add statistics (win rate, streaks)
- Replace local file storage with database
- Add internationalization (multi-language support)
