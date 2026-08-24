# Code Smell Audit — `main` (commit `04e3db4`)

**Target File:** `snake.cpp` at commit `04e3db4`  
**Tool / Calibration:** Fowler 23-smell taxonomy with C1–C4 accuracy calibration.

---

## 1. Summary of Identified Smells

| Category | Smell | Location (`file:line`) | Severity | Confidence | Primary Fix |
|---|---|---|---|---|---|
| **Dispensables** | Duplicate Code | `snake.cpp:149-178` & `snake.cpp:181-209` | HIGH | C4 — Certain | Extract Method / Unify Setup & Reset |
| **Change Preventers** | Divergent Change | `snake.cpp:69-94` | HIGH | C3 — High | Extract Class (Renderer, Physics, State) |
| **Bloaters** | Data Clumps | `snake.cpp:72-78` | MEDIUM | C3 — High | Extract Class / Struct `Snake` |
| **Bloaters** | Long Method | `snake.cpp:110-147` | HIGH | C3 — High | Extract Method (HUD, Grid, Cell Render) |
| **Bloaters** | Long Method | `snake.cpp:280-313` | MEDIUM | C3 — High | Extract Method (Input Handler, Replay) |
| **Bloaters** | Primitive Obsession | `snake.cpp:80` | MEDIUM | C3 — High | Replace Data Value with Object / Theme |
| **OO Abusers** | Switch Statements | `snake.cpp:290-298` | MEDIUM | C3 — High | Replace Conditional with Command Mapping |
| **Dispensables** | Dead Code | `snake.cpp:52-58` | LOW | C2 — Medium | Delete Unused Screen Clear in Game Loop |
| **Dispensables** | Duplicate Code | `snake.cpp:114-115` & `snake.cpp:145-146` | LOW | C3 — High | Extract Method (Draw Horizontal Border) |
| **Dispensables** | Comments | `snake.cpp:88` & `snake.cpp:180` | LOW | C3 — High | Remove Historical Changelog Comments |

---

## 2. Detailed Findings

### 2.1 Duplicate Code
- **Location:** `snake.cpp:149-178` (`setupGame`) and `snake.cpp:181-209` (`resetGame`)
- **Severity:** HIGH
- **Confidence:** C4 — Certain
- **Evidence:** `setupGame()` (`snake.cpp:149-178`) and `resetGame()` (`snake.cpp:181-209`) contain identical initialization sequences: clearing collections, setting default score and level, repositioning the snake head at grid center, calling food generation, running a loop of 5 random obstacle placements, and configuring emoji symbols.
- **Impact:** Any modification to board initialization (e.g. changing starting position, initial obstacle count, or multi-snake state) must be repeated identically in both functions; divergence between them leads to subtle bugs upon restart.

### 2.2 Divergent Change
- **Location:** `snake.cpp:69-94` (`SnakeGame` class declaration)
- **Severity:** HIGH
- **Confidence:** C3 — High
- **Evidence:** The `SnakeGame` class (`snake.cpp:69-94`) acts as a monolith handling multiple unrelated responsibilities: console cursor positioning and terminal emoji drawing (`snake.cpp:110-147`), obstacle generation algorithms (`snake.cpp:164-170`), game loop timing (`snake.cpp:286`), keyboard input decoding (`snake.cpp:287-299`), collision physics (`snake.cpp:242-246`), and interactive text menus (`snake.cpp:260-279`).
- **Impact:** Modifying rendering (e.g. supporting alternative terminal characters), input schemes (e.g. mapping new controls), or game physics (e.g. multi-player collision) requires editing this single class.

### 2.3 Data Clumps
- **Location:** `snake.cpp:72-78` (`snake`, `dir`, `score`, `gameOver`)
- **Severity:** MEDIUM
- **Confidence:** C3 — High
- **Evidence:** The fields `deque<Position> snake` (`snake.cpp:72`), `Direction dir` (`snake.cpp:78`), `int score` (`snake.cpp:75`), and `bool gameOver` (`snake.cpp:76`) represent the state of a snake entity. They are manipulated together across `setupGame()` (`snake.cpp:151-157`), `resetGame()` (`snake.cpp:183-187`), and `logic()` (`snake.cpp:236-256`), yet exist as disconnected loose fields.
- **Impact:** Supporting multiple snakes requires cloning this group of fields into `snake2`, `dir2`, `score2`, etc., resulting in Shotgun Surgery across `snake.cpp:69-313`.

### 2.4 Long Method
- **Location:** `snake.cpp:110-147` (`SnakeGame::drawBoard`)
- **Severity:** HIGH
- **Confidence:** C3 — High
- **Evidence:** `drawBoard()` spans 38 lines (`snake.cpp:110-147`) and interleaves console cursor manipulation, scoreboard formatting, top border drawing, 2D coordinate loops, linear search for snake segments (`snake.cpp:126-132`), obstacle lookups, and bottom border drawing.
- **Impact:** Difficult to read and modify; visual rendering logic is tangled with spatial entity search.

### 2.5 Long Method
- **Location:** `snake.cpp:280-313` (`SnakeGame::gameLoop`)
- **Severity:** MEDIUM
- **Confidence:** C3 — High
- **Evidence:** `gameLoop()` spans 34 lines (`snake.cpp:280-313`), combining frame sleep delay (`snake.cpp:286`), non-blocking input capture, compound keyboard key code parsing (`snake.cpp:290-298`), physics update calls, game over screen formatting, score readout, and interactive replay prompts (`snake.cpp:307-312`).
- **Impact:** Violates separation of concerns between game loop scheduling, input polling, and UI dialog management.

### 2.6 Primitive Obsession
- **Location:** `snake.cpp:80` (`headSymbol`, `bodySymbol`, `foodSymbol`, `wallSymbol`)
- **Severity:** MEDIUM
- **Confidence:** C3 — High
- **Evidence:** The graphical representation of game entities is managed through loose `string` primitives (`snake.cpp:80`) that are conditionally mutated in `updateLevelAndSymbols()` (`snake.cpp:212-231`) using hardcoded string literals.
- **Impact:** Scattering emoji literals across functions makes theming fragile and couples domain state to visual glyphs.

### 2.7 Switch Statements / Complex Conditionals
- **Location:** `snake.cpp:290-298` (Key code dispatch in `gameLoop`)
- **Severity:** MEDIUM
- **Confidence:** C3 — High
- **Evidence:** The input handling block in `snake.cpp:290-298` evaluates an 8-part compound boolean expression chaining keyboard character codes and numerical scan codes with direction state checks.
- **Impact:** Adding new key bindings or additional player inputs increases conditional nesting complexity.

### 2.8 Dead Code
- **Location:** `snake.cpp:52-58` (`clearScreen` during active loop)
- **Severity:** LOW
- **Confidence:** C2 — Medium
- **Evidence:** The `clearScreen()` function (`snake.cpp:52-58`) executes shell `system("cls")` commands, but active gameplay loop exclusively uses `moveCursorToTop()` (`snake.cpp:59-66`) for flicker-free rendering.
- **Impact:** Retains unnecessary system call dependencies when ANSI escapes suffice.

### 2.9 Duplicate Code
- **Location:** `snake.cpp:114-115` & `snake.cpp:145-146` (Wall border loops)
- **Severity:** LOW
- **Confidence:** C3 — High
- **Evidence:** `drawBoard()` duplicates the exact horizontal border generation loop `for (int i = 0; i < width + 2; i++) cout << wallSymbol; cout << "\n";` at both the top (`snake.cpp:114-115`) and bottom (`snake.cpp:145-146`) of the board.
- **Impact:** Minor code duplication that can be consolidated into a reusable helper.

### 2.10 Comments (Excessive / Outdated)
- **Location:** `snake.cpp:88` & `snake.cpp:180`
- **Severity:** LOW
- **Confidence:** C3 — High
- **Evidence:** Comments like `// fixed reset` (`snake.cpp:88`) and `// ---------- FIX: resetGame now completely resets all game state ----------` (`snake.cpp:180`) serve as historical commit logs embedded directly in source code.
- **Impact:** Adds noise without providing insight into current algorithm behavior.
