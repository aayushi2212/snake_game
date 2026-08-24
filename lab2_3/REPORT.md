# Lab 2_3 — Group A16

---

## 1. Tool and install route — [3]

| | |
|---|---|
| Agent used for run 2 | Antigravity IDE Agent (Gemini 3.7 Flash) |
| `ubiquitous-language` install route | Vendored workspace skills (`it643-content/skills/ubiquitous-language`) |
| `refactoring/` pack install route | Vendored workspace skills (`it643-content/skills/refactoring`) |

The skills were vendored in the course content directory and loaded directly into the agent context. `ubiquitous-language` has `disable-model-invocation: true`, so it was invoked explicitly to generate the domain glossary. The `refactoring/` pack was referenced for Fowler smell taxonomy and the C1–C4 accuracy calibration model.

---

## 2. What I changed in the glossary — [4]

The generated file is at `lab2_3/UBIQUITOUS_LANGUAGE.md`.
1. Pruned low-level implementation and framework artifacts (`deque`, `conio.h`, `_kbhit`, `Sleep`, `cin`, `gotoxy`) to keep the glossary focused strictly on domain terminology.
2. Canonicalized domain terms: resolved ambiguity between **Food**, **Fruit**, and **Apple** in favor of **Food**, while treating emojis as level-driven visual skins.
3. Distinguished **Grid** (the 2D coordinate space) from **Board** (the rendered visual frame) and **Obstacle** (interior hazards) from **Wall** (boundary perimeter).
4. Explicitly documented the missing **Player** abstraction and its 1-to-1 relationship with controlled **Snakes**.

---

## 3. Smell delta — [6]

Reports: `lab2_3/audits/main.md` (the code as you received it) and `lab2_3/audits/lab1-head.md` (after your Lab-1 PR).

| | count | representative site (`file:line`) |
|---|---|---|
| Smells my Lab-1 PR **introduced** | 7 | `snake.cpp:72-84` |
| Smells my Lab-1 PR **left untouched** | 4 | `snake.cpp:156-187` |
| Smells my Lab-1 PR **removed** | 0 | None (`snake.cpp:1-408`) |

The third row will probably be zero. Leave it in.

---

## 4. Rejected candidates — [6]

At least three things the agent reported that are *not* real findings on this codebase.

| smell reported | `file:line` | why it does not hold |
|---|---|---|
| Large Class | `snake.cpp:69` | `SnakeGame` is under 250 lines on `main` and represents a compact, single-file arcade game; splitting it into multiple micro-classes prematurely adds unnecessary indirection. |
| Primitive Obsession | `snake.cpp:20` | `Position { int x, y; }` is already a dedicated lightweight data struct representing 2D integer coordinates; wrapping `x` and `y` in further abstractions provides no tangible benefit. |
| Speculative Generality | `snake.cpp:21` | The `Direction` enum directly models the four cardinal movement directions used by the game engine with strict type safety rather than speculative indirection. |
| Dead Code | `snake.cpp:29-50` | The POSIX terminal handling in the `#else` block is essential cross-platform support for Linux/macOS, even though execution on Windows uses `<conio.h>`. |

---

## 5. Commit map — [7]

Run `lab2_3/check-lab2_3.sh` and paste the table it prints.

| # | sha | subject | what it is |
|---|---|---|---|
| 1 | 09bbd19 | Add ubiquitous language domain glossary | glossary |
| 2 | e2cc74e | Add code smell audit for main | smell report |
| 3 | 57c47e2 | Refactor so that how many snakes there are is written down in exactly one place | the refactor alone |
| 4 | 2275f52 | Now add the second player | the feature alone |

---

## 6. Two-run measurement — [4]

Run 1 is your Lab-1 branch — the numbers you already reported. Run 2 is commit 4 alone.

| | Run 1 (Lab 1) | Run 2 (commit 4) |
|---|---|---|
| Smells introduced | 7 | 0 |
| Lines changed, `git diff --shortstat -w` | 184 (151+, 33-) | 55 (41+, 14-) |
| Lines changed, **raw** (no `-w`) | 786 (452+, 334-) | 55 (41+, 14-) |
| Functions reached | 8 | 3 |
| Prompts to working code | 4 | 1 |
| Wall-clock time | ~35 min | ~5 min |

Commit 3 (the refactor) on its own: 222 lines `-w` (144+, 78-), 242 raw (154+, 88-).

`check-lab2_3.sh` prints the four line-count numbers for run 2. Use them — they are measured
the same way for every group, which is what makes the class comparison mean anything.

---

## 7. Analysis Q1–Q2 — [5]

**Q1. Which smell did commit 3 actually fix?**
Commit 3 fixed **Shotgun Surgery** (`snake.cpp:72-84, 108, 115-163, 166-180, 202-217, 249-338, 359-408`), **Data Clumps** (`snake.cpp:72-78`), and **Duplicate Code** (`snake.cpp:149-178` vs `snake.cpp:181-209`). Before refactoring, snake cardinality was hardcoded across eight methods. Adding a snake required duplicating loose fields (`snake2`, `dir2`, `score2`), cloning collision and eating loops in `logic()`, duplicating draw passes in `drawBoard()`, and synchronizing initialization in `setupGame()` and `resetGame()`. By encapsulating snake state in `struct Snake` and managing snakes in `vector<Snake> snakes` initialized in `initSnakes()`, snake count is defined in one place. Movement, collision, rendering, and food placement now operate iteratively across the collection.

**Q2. Compare commit 4 to your Lab-1 diff.**
In Lab 1, adding Player 2 cost 184 lines (-w) / 786 lines (raw) across 8 functions and introduced 7 code smells (Shotgun Surgery, 3 Duplicate Code instances, 2 Long Methods, Temporary Fields). In Run 2, Commit 4 added the identical feature in 55 lines (-w / raw) across 3 functions (`initSnakes`, `drawBoard`, `gameLoop`) with 0 new smells. Because physics, collision, and rendering were already generalized in Commit 3, Commit 4 only registered the second snake in `initSnakes()`, bound WASD keys in `gameLoop()`, and displayed scores. Feature cost and blast radius dropped by over 70% while preserving identical user-facing behavior.

---

## 8. Analysis Q3–Q4 — [5]

**Q3. Go back through your Lab-1 `LLM-LOG.md`. Did the assistant ever suggest restructuring before adding the feature?**
No. In Lab 1, Prompt 1 instructed: *"Do not do anything else. No new menus, no colours, no renaming, no tidying up... If you think the code needs restructuring... Do not act on it."* The assistant followed instructions literally, cloning fields (`snake2`, `dir2`, `score2`) and duplicating logic inline. For the assistant to propose restructuring, the prompt would need to explicitly request architectural separation—prompting the agent to audit smells, decouple snake state into an entity abstraction, and commit refactoring prior to feature work.

**Q4. How do you know commit 3 did not change behaviour?**
We cannot prove mathematically that behavior remained 100% identical because the repository lacks automated tests. We verified behavior through code inspection and manual playthroughs (confirming that WASD and arrow keys steered the snake, food spawned on empty cells, obstacles blocked paths, level thresholds triggered emoji updates, and scores reset on replay). To truly know with high confidence, we would need automated regression suites: deterministic PRNG seeding, headless input simulation asserting board state invariant equality, and unit tests for collision matrix logic.

---

Sections 7 and 8 together: **500 words maximum.**

## If you did not finish

Completed fully.
