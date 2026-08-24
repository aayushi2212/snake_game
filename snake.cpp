#include <iostream>
#include <deque>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#endif

using namespace std;

struct Position { int x, y; };
enum Direction { UP, DOWN, LEFT, RIGHT };

struct Snake {
    int id = 1;
    deque<Position> body;
    Direction dir = RIGHT;
    int score = 0;
    bool lost = false;
};

// cross platform input
#ifdef _WIN32
bool kbhit_custom() { return _kbhit(); }
char getch_custom() { return _getch(); }
void sleep_ms(int ms) { Sleep(ms); }
#else
bool kbhit_custom() {
    termios oldt, newt;
    int ch, oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) { ungetc(ch, stdin); return true; }
    return false;
}
char getch_custom() { return getchar(); }
void sleep_ms(int ms) { this_thread::sleep_for(chrono::milliseconds(ms)); }
#endif

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[H";
#endif
}
void moveCursorToTop() {
#ifdef _WIN32
    COORD coord = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
#else
    cout << "\033[H";
#endif
}

// ================= CLASS START =======================
class SnakeGame {
private:
    int width = 20, height = 15;
    vector<Snake> snakes;
    Position food;
    vector<Position> obstacles;
    int level = 1;
    bool gameOver = false;
    bool utf8 = true;

    string headSymbol = "🐍", bodySymbol = "🟩", foodSymbol = "🪶", wallSymbol = "🧱";

    void initSnakes();
    bool isOccupied(int x, int y) const;

public:
    SnakeGame() { srand((unsigned)time(0)); }

    void showMenu();
    void showInstructions();
    void setupGame();
    void resetGame();
    void generateFood();
    void updateLevelAndSymbols();
    void drawBoard();
    void logic();
    void gameLoop();
};

// ================= CLASS METHODS ====================

void SnakeGame::initSnakes() {
    snakes.clear();
    
    // Player 1
    Snake s1;
    s1.id = 1;
    s1.body.push_back({width / 2, height / 2});
    s1.dir = RIGHT;
    s1.score = 0;
    s1.lost = false;
    snakes.push_back(s1);

    // Player 2
    Snake s2;
    s2.id = 2;
    s2.body.push_back({width / 2, height / 2 + 3});
    s2.dir = LEFT;
    s2.score = 0;
    s2.lost = false;
    snakes.push_back(s2);
}

bool SnakeGame::isOccupied(int x, int y) const {
    if (x == food.x && y == food.y) return true;
    for (const auto &s : snakes) {
        for (const auto &seg : s.body) {
            if (seg.x == x && seg.y == y) return true;
        }
    }
    for (const auto &o : obstacles) {
        if (o.x == x && o.y == y) return true;
    }
    return false;
}

void SnakeGame::generateFood() {
    bool valid = false;
    while (!valid) {
        valid = true;
        food = {rand() % width, rand() % height};
        for (const auto &s : snakes) {
            for (const auto &seg : s.body) {
                if (seg.x == food.x && seg.y == food.y) valid = false;
            }
        }
        for (const auto &o : obstacles) {
            if (o.x == food.x && o.y == food.y) valid = false;
        }
    }
}

void SnakeGame::drawBoard() {
    moveCursorToTop();
    if (snakes.size() == 1) {
        cout << "Score: " << snakes[0].score << "   Level: " << level << "\n";
    } else {
        for (size_t i = 0; i < snakes.size(); i++) {
            cout << "Player " << snakes[i].id << " Score: " << snakes[i].score << "   ";
        }
        cout << "Level: " << level << "\n";
    }

    for (int i = 0; i < width + 2; i++) cout << wallSymbol;
    cout << "\n";

    for (int y = 0; y < height; y++) {
        cout << wallSymbol;
        for (int x = 0; x < width; x++) {
            bool printed = false;

            for (const auto &s : snakes) {
                if (!s.body.empty() && x == s.body.front().x && y == s.body.front().y) {
                    cout << headSymbol;
                    printed = true;
                    break;
                }
                for (size_t i = 1; i < s.body.size(); i++) {
                    if (s.body[i].x == x && s.body[i].y == y) {
                        cout << bodySymbol;
                        printed = true;
                        break;
                    }
                }
                if (printed) break;
            }

            if (!printed && x == food.x && y == food.y) { cout << foodSymbol; printed = true; }

            for (auto &o : obstacles)
                if (!printed && o.x == x && o.y == y) { cout << wallSymbol; printed = true; }

            if (!printed) cout << "  ";
        }
        cout << wallSymbol << "\n";
    }

    for (int i = 0; i < width + 2; i++) cout << wallSymbol;
    cout << "\n";
}

void SnakeGame::setupGame() {
    resetGame();
}

void SnakeGame::resetGame() {
    level = 1;
    gameOver = false;
    utf8 = true;
    headSymbol = "🐍";
    bodySymbol = "🟩";
    foodSymbol = "🪶";
    wallSymbol = "🧱";

    obstacles.clear();
    initSnakes();

    generateFood();
    for (int i = 0; i < 5; i++) {
        Position o;
        do {
            o = {rand() % (width - 2) + 1, rand() % (height - 2) + 1};
        } while (isOccupied(o.x, o.y));
        obstacles.push_back(o);
    }
}

void SnakeGame::updateLevelAndSymbols() {
    int maxScore = 0;
    for (const auto &s : snakes) {
        if (s.score > maxScore) maxScore = s.score;
    }
    level = maxScore / 5 + 1;
    if (utf8) {
        if (maxScore >= 10) foodSymbol = "🍏";
        else if (maxScore >= 5) foodSymbol = "🍎";
        else foodSymbol = "🪶";

        if (maxScore >= 10) wallSymbol = "🪨";
        else if (maxScore >= 5) wallSymbol = "🌳";
        else wallSymbol = "🧱";

        headSymbol = "🐍";
        bodySymbol = "🟩";
    } else {
        foodSymbol = "*";
        wallSymbol = "#";
        headSymbol = "@";
        bodySymbol = "o";
    }
}

void SnakeGame::logic() {
    if (snakes.empty()) return;

    vector<Position> newHeads(snakes.size());
    for (size_t i = 0; i < snakes.size(); i++) {
        if (snakes[i].body.empty()) continue;
        Position nh = snakes[i].body.front();
        if (snakes[i].dir == UP) nh.y--;
        else if (snakes[i].dir == DOWN) nh.y++;
        else if (snakes[i].dir == LEFT) nh.x--;
        else if (snakes[i].dir == RIGHT) nh.x++;
        newHeads[i] = nh;
    }

    // Collision checks for each snake
    for (size_t i = 0; i < snakes.size(); i++) {
        const Position &nh = newHeads[i];

        // Wall collision
        if (nh.x < 0 || nh.x >= width || nh.y < 0 || nh.y >= height) {
            gameOver = true;
            snakes[i].lost = true;
        }

        // Obstacle collision
        for (const auto &o : obstacles) {
            if (nh.x == o.x && nh.y == o.y) {
                gameOver = true;
                snakes[i].lost = true;
            }
        }

        // Snake body collisions (self and other snakes)
        for (size_t j = 0; j < snakes.size(); j++) {
            for (const auto &seg : snakes[j].body) {
                if (nh.x == seg.x && nh.y == seg.y) {
                    gameOver = true;
                    snakes[i].lost = true;
                }
            }
        }
    }

    // Head-on collisions
    for (size_t i = 0; i < snakes.size(); i++) {
        for (size_t j = i + 1; j < snakes.size(); j++) {
            if (newHeads[i].x == newHeads[j].x && newHeads[i].y == newHeads[j].y) {
                gameOver = true;
                snakes[i].lost = true;
                snakes[j].lost = true;
            }
        }
    }

    if (gameOver) return;

    // Movement and food consumption
    bool anyAte = false;
    for (size_t i = 0; i < snakes.size(); i++) {
        snakes[i].body.push_front(newHeads[i]);
        if (newHeads[i].x == food.x && newHeads[i].y == food.y) {
            snakes[i].score++;
            anyAte = true;
        } else {
            snakes[i].body.pop_back();
        }
    }

    if (anyAte) {
        updateLevelAndSymbols();
        generateFood();
    }
}

void SnakeGame::showMenu() {
    clearScreen();
    cout << "==============================\n";
    cout << "     🐍 SNAKE ADVENTURE 🐍    \n";
    cout << "==============================\n\n";
    cout << "1️⃣  Start Game\n";
    cout << "2️⃣  Instructions\n";
    cout << "3️⃣  Exit\n\n";
    cout << "Select an option: ";
}

void SnakeGame::showInstructions() {
    clearScreen();
    cout << "=== Instructions ===\n";
    cout << "Use Arrow Keys or W A S D to move\n";
    cout << "Eat food to grow\n";
    cout << "Avoid walls and obstacles!\n\n";
    cout << "Press any key to return...";
    getch_custom();
}

void SnakeGame::gameLoop() {
    if (snakes.empty()) setupGame();

    while (!gameOver) {
        drawBoard();
        sleep_ms(200);
        if (kbhit_custom()) {
            char key = getch_custom();
            // Player 1 controls (Arrow keys)
            if (snakes.size() > 0) {
                Direction &dir1 = snakes[0].dir;
                if ((key == 72 && dir1 != DOWN) || (key == 80 && dir1 != UP) ||
                    (key == 75 && dir1 != RIGHT) || (key == 77 && dir1 != LEFT)) {
                    if (key == 72) dir1 = UP;
                    else if (key == 80) dir1 = DOWN;
                    else if (key == 75) dir1 = LEFT;
                    else if (key == 77) dir1 = RIGHT;
                }
            }
            // Player 2 controls (W A S D)
            if (snakes.size() > 1) {
                Direction &dir2 = snakes[1].dir;
                if ((key == 'w' && dir2 != DOWN) || (key == 's' && dir2 != UP) ||
                    (key == 'a' && dir2 != RIGHT) || (key == 'd' && dir2 != LEFT)) {
                    if (key == 'w') dir2 = UP;
                    else if (key == 's') dir2 = DOWN;
                    else if (key == 'a') dir2 = LEFT;
                    else if (key == 'd') dir2 = RIGHT;
                }
            }
        }
        logic();
    }

    clearScreen();
    cout << "💀 Game Over! 💀\n";
    if (snakes.size() > 1 && snakes[0].lost && snakes[1].lost) {
        cout << "Both Players Lost!\n";
    } else if (snakes.size() > 0 && snakes[0].lost) {
        cout << "Player 1 Lost!\n";
    } else if (snakes.size() > 1 && snakes[1].lost) {
        cout << "Player 2 Lost!\n";
    }
    for (size_t i = 0; i < snakes.size(); i++) {
        cout << "Player " << snakes[i].id << " Score: " << snakes[i].score << "\n";
    }
    cout << "\nPlay again? (y/n): ";
    char c; cin >> c;
    if (c == 'y' || c == 'Y') {
        resetGame();
        gameLoop();
    }
}

// ==================== MAIN ============================
int main() {
#ifdef _WIN32
    system("chcp 65001 >nul");
    SetConsoleOutputCP(CP_UTF8);
#endif

    SnakeGame game;
    int choice;
    do {
        game.showMenu();
        cin >> choice;
        if (choice == 1) { game.setupGame(); game.gameLoop(); }
        else if (choice == 2) { game.showInstructions(); }
        else if (choice == 3) { cout << "Exiting game... Goodbye!\n"; }
        else { cout << "Invalid choice.\n"; }
    } while (choice != 3);

    return 0;
}
