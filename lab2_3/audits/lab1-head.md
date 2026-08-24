# Code Smell Audit — Lab 1 Head (`feat/multiplayer` commit `a2d4a94`)

**Target File:** `snake.cpp` at commit `a2d4a94`  
**Tool / Calibration:** Fowler 23-smell taxonomy with C1–C4 accuracy calibration.

---

## 1. Summary of Identified Smells

| Category | Smell | Location (`file:line`) | Severity | Confidence | Status vs `main` |
|---|---|---|---|---|---|
| **Change Preventers** | Shotgun Surgery | `snake.cpp:72-84, 108, 115-163, 166-180, 202-217, 249-338, 359-408` | HIGH | C4 — Certain | **Introduced** |
| **Dispensables** | Duplicate Code | `snake.cpp:252-320` (Snake 1 vs Snake 2 logic) | HIGH | C4 — Certain | **Introduced** |
| **Dispensables** | Duplicate Code | `snake.cpp:125-144` (Snake 1 vs Snake 2 drawing) | MEDIUM | C4 — Certain | **Introduced** |
| **Dispensables** | Duplicate Code | `snake.cpp:368-386` (P1 vs P2 input branches) | MEDIUM | C3 — High | **Introduced** |
| **Bloaters** | Long Method | `snake.cpp:249-338` (`SnakeGame::logic`) | HIGH | C3 — High | **Introduced / Worsened** |
| **Bloaters** | Long Method | `snake.cpp:115-163` (`SnakeGame::drawBoard`) | HIGH | C3 — High | **Introduced / Worsened** |
| **Bloaters** | Long Method | `snake.cpp:359-408` (`SnakeGame::gameLoop`) | MEDIUM | C3 — High | **Introduced / Worsened** |
| **OO Abusers** | Temporary Field | `snake.cpp:80-81` (`p1Lost`, `p2Lost`) | MEDIUM | C3 — High | **Introduced** |
| **Dispensables** | Duplicate Code | `snake.cpp:156-187` & `snake.cpp:190-221` (Setup vs Reset) | HIGH | C4 — Certain | Left Untouched |
| **Change Preventers** | Divergent Change | `snake.cpp:69-103` (`SnakeGame` class) | HIGH | C3 — High | Left Untouched |
| **Bloaters** | Primitive Obsession | `snake.cpp:87` (Loose emoji strings) | MEDIUM | C3 — High | Left Untouched |
| **Dispensables** | Dead Code | `snake.cpp:52-58` (`clearScreen` in gameplay) | LOW | C2 — Medium | Left Untouched |

---

## 2. Detailed Findings

### 2.1 Shotgun Surgery (Introduced)
- **Location:** `snake.cpp:72-84, 108, 115-163, 166-180, 202-217, 249-338, 359-408`
- **Severity:** HIGH
- **Confidence:** C4 — Certain
- **Evidence:** Adding the 2-player feature in Lab 1 required simultaneous edits across eight distinct methods and declaration sections (`snake.cpp:72-84, 108, 115-163, 166-180, 202-217, 249-338, 359-408`) because the snake cardinality was hardcoded throughout the class rather than encapsulated in a collection.
- **Impact:** Adding a third snake or modifying game mechanics requires shotgun surgery across every method in `SnakeGame` (`snake.cpp:69-408`).

### 2.2 Duplicate Code (Introduced)
- **Location:** `snake.cpp:252-320` (`logic` method)
- **Severity:** HIGH
- **Confidence:** C4 — Certain
- **Evidence:** Movement position updates (`snake.cpp:252-257` vs `snake.cpp:259-264`), boundary and obstacle collision loops (`snake.cpp:267-282` vs `snake.cpp:285-300`), and food eating score increments (`snake.cpp:310-314` vs `snake.cpp:316-320`) are copy-pasted implementations for Snake 1 and Snake 2.
- **Impact:** Any bug fix or rule tweak must be manually synchronized across both copies; failure to do so produces inconsistent player physics.

### 2.3 Duplicate Code (Introduced)
- **Location:** `snake.cpp:125-144` (`drawBoard` method)
- **Severity:** MEDIUM
- **Confidence:** C4 — Certain
- **Evidence:** Head rendering (`snake.cpp:125-129`) and body segment scanning loops (`snake.cpp:131-144`) duplicate the identical rendering algorithm separately for `snake` and `snake2`.
- **Impact:** Inflates rendering complexity and doubles grid search iterations per frame.

### 2.4 Duplicate Code (Introduced)
- **Location:** `snake.cpp:368-386` (`gameLoop` method)
- **Severity:** MEDIUM
- **Confidence:** C3 — High
- **Evidence:** Keyboard polling in `gameLoop()` implements duplicate direction-reversal guard logic for Player 1 arrow keys (`snake.cpp:368-376`) and Player 2 WASD keys (`snake.cpp:378-386`).
- **Impact:** Input dispatch logic is tightly coupled to individual snake variables rather than parameterized.

### 2.5 Long Method (Introduced / Worsened)
- **Location:** `snake.cpp:249-338` (`logic` method)
- **Severity:** HIGH
- **Confidence:** C3 — High
- **Evidence:** `logic()` grew from 24 lines to 90 lines (`snake.cpp:249-338`) by inlining collision detection, head-on crash handling (`snake.cpp:303-308`), score increments, level checks, and food regeneration.
- **Impact:** High cognitive load making game rules prone to regression.

### 2.6 Long Method (Introduced / Worsened)
- **Location:** `snake.cpp:115-163` (`drawBoard` method)
- **Severity:** HIGH
- **Confidence:** C3 — High
- **Evidence:** `drawBoard()` expanded to 49 lines (`snake.cpp:115-163`), embedding multi-player score formatting, wall boundaries, and separate rendering loops for both snakes.
- **Impact:** Render pipeline is unmodularized and difficult to unit test.

### 2.7 Temporary Field (Introduced)
- **Location:** `snake.cpp:80-81` (`p1Lost`, `p2Lost`)
- **Severity:** MEDIUM
- **Confidence:** C3 — High
- **Evidence:** `p1Lost` and `p2Lost` (`snake.cpp:80-81`) are class-level member variables used solely to communicate which player died between `logic()` (`snake.cpp:270, 288`) and the game over screen in `gameLoop()` (`snake.cpp:391-397`).
- **Impact:** Pollutes class state with single-use flags.

### 2.8 Duplicate Code (Left Untouched)
- **Location:** `snake.cpp:156-187` & `snake.cpp:190-221` (Setup vs Reset)
- **Severity:** HIGH
- **Confidence:** C4 — Certain
- **Evidence:** `setupGame()` (`snake.cpp:156-187`) and `resetGame()` (`snake.cpp:190-221`) still duplicate all game initialization, obstacle generation loops, and symbol resets verbatim.
- **Impact:** Retains existing technical debt from `main`.

### 2.9 Divergent Change (Left Untouched)
- **Location:** `snake.cpp:69-103` (`SnakeGame` class declaration)
- **Severity:** HIGH
- **Confidence:** C3 — High
- **Evidence:** `SnakeGame` continues to combine rendering, input dispatch, physics, and state management (`snake.cpp:69-103`).
- **Impact:** Monolith continues to accumulate complexity with every new feature.
