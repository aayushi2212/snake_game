# Ubiquitous Language

## Core Game Entities

| Term | Definition | Aliases to avoid | In code |
|---|---|---|---|
| **Snake** | The player-controlled entity comprising a directed head and a sequence of trailing body segments. | Serpent, worm, avatar | `snake` — `snake.cpp:72` |
| **Head** | The leading coordinate of a snake that drives movement and initiates collisions. | Front, tip, leader | `snake.front()` — `snake.cpp:122` |
| **Body Segment** | An individual coordinate unit following behind the snake's head that elongates when food is consumed. | Tail, piece, block, node | `snake[i]` — `snake.cpp:127` |
| **Food** | A consumable item spawned randomly on unoccupied grid coordinates that increases score and lengthens the snake upon consumption. | Fruit, apple, prize, collectible | `food` — `snake.cpp:73` |
| **Obstacle** | A stationary hazard placed randomly within the grid interior that triggers game over upon snake head contact. | Rock, tree, hazard, barrier | `obstacles` — `snake.cpp:74` |
| **Wall** | The fixed boundary perimeter enclosing the grid that terminates the game upon collision. | Border, edge, fence | `wallSymbol` — `snake.cpp:80` |
| **Grid** | The two-dimensional discrete coordinate system bounded by walls in which entities reside. | Board, map, arena, playfield | `width`, `height` — `snake.cpp:71` |

## Game Mechanics & State

| Term | Definition | Aliases to avoid | In code |
|---|---|---|---|
| **Player** | A participant who controls a specific snake using assigned input controls. | User, gamer, actor | *(absent)* — `snake.cpp:69` ⚠ |
| **Tick** | A single discrete discrete-time cycle of the game loop advancing entity state and checking collisions. | Frame, iteration, step, sleep | `gameLoop` loop — `snake.cpp:284` |
| **Direction** | The cardinal orientation (UP, DOWN, LEFT, RIGHT) in which a snake moves during the next tick. | Heading, orientation, vector | `Direction` — `snake.cpp:21` |
| **Collision** | An event occurring when a snake head occupies the coordinate of a wall, obstacle, snake body, or other snake head. | Hit, crash, death, impact | `gameOver` checks — `snake.cpp:243-245` |
| **Score** | The total quantity of food items successfully consumed by a player in the current session. | Points, count, fruits eaten | `score` — `snake.cpp:75` |
| **Level** | The progression tier determined by score that updates visual themes and entity representations. | Stage, difficulty, world | `level` — `snake.cpp:75` |
| **Game Over** | The terminal state reached when any snake triggers a fatal collision, ending active gameplay. | Defeat, end game, death | `gameOver` — `snake.cpp:76` |

## Relationships

- A **Grid** is enclosed by outer **Walls** and contains zero or more **Obstacles**, one **Food**, and one or more **Snakes**.
- A **Player** controls exactly one **Snake**.
- A **Snake** consists of exactly one **Head** and zero or more **Body Segments**.
- Consuming a **Food** item increments the player's **Score** and extends the **Snake** by one **Body Segment**.
- A **Level** scales upward every 5 points of **Score**, modifying the visual appearance of **Food** and **Walls**.
- Any **Collision** between a **Snake Head** and a **Wall**, **Obstacle**, or **Body Segment** immediately triggers **Game Over**.

## Example dialogue

> **Developer:** "When the game loop runs a **Tick**, does every **Snake** move simultaneously?"  
> **Domain Expert:** "Yes. In each **Tick**, every active **Snake** advances one unit in its current **Direction**. If its **Head** enters the coordinate of **Food**, the snake grows and the **Score** increases."  
> **Developer:** "What happens if a **Snake Head** moves into a coordinate occupied by a **Wall** or **Obstacle**?"  
> **Domain Expert:** "That causes an immediate fatal **Collision**, setting the game into **Game Over**."  
> **Developer:** "Does the **Level** affect game speed or only the visual rendering?"  
> **Domain Expert:** "The **Level** represents visual tier progression based on **Score** milestones (every 5 points), altering the emoji symbols for **Food** and **Walls**."

## Flagged ambiguities

- **Food vs Fruit vs Apple**: The codebase names the field `food` (`snake.cpp:73`), while user-facing docs in `README.md:11` reference "🍎" and "fruit", and the symbol switcher (`snake.cpp:215-217`) uses apples and feathers. **Resolution**: Canonicalize on **Food** as the domain entity; fruit/apple/feather are visual representations of food.
- **Board vs Grid**: `snake.cpp:110` names the rendering function `drawBoard()`, while coordinate dimensions are `width` and `height`. **Resolution**: Canonicalize on **Grid** for the 2D coordinate game space and **Board** strictly for the rendered visual frame.
- **Player vs Snake**: In single-player, `Player` and `Snake` are conflated in `SnakeGame` fields (`score`, `dir`, `snake`). In multi-player, multiple `Snakes` exist, each owned by an individual `Player`. **Resolution**: Keep **Player** (the controlling actor) and **Snake** (the entity on the grid) conceptually separated.
- **Obstacle vs Wall**: Both trigger death on collision, but walls form the rectangular outer boundary (`snake.cpp:114`) whereas obstacles are randomly placed coordinate blocks inside the playable area (`snake.cpp:164`). **Resolution**: Canonicalize **Wall** for boundary perimeter and **Obstacle** for interior hazards.

## Code drift

| Canonical term | Called in code | Location | Note |
|---|---|---|---|
| **Player** | *(absent)* | `snake.cpp:69-80` | Conceptually implicit on `main`; fields `score`, `dir`, and `snake` belong to a player entity but sit directly in `SnakeGame`. |
| **Grid** | `width` / `height` / `drawBoard` | `snake.cpp:71, 110` | The 2D bounded playing space has no dedicated abstraction; dimensions are raw integers on `SnakeGame`. |
| **Tick** | *(absent)* | `snake.cpp:286` | Game tick execution is implemented inline as an ad-hoc loop with `sleep_ms(200)` rather than a formalized tick cycle. |
| **Food** | `food` / `foodSymbol` | `snake.cpp:73, 80` | Food entity is a bare `Position` with loose emoji string representation rather than a unified entity. |
| **Wall** | `wallSymbol` | `snake.cpp:80, 114` | Boundary walls are hardcoded loop bounds during rendering rather than queryable grid components. |
