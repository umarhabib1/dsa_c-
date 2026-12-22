    #include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <windows.h>

using namespace std;

const int WIDTH = 30;
const int HEIGHT = 20;

struct Asteroid {
    int x, y;
};

void setCursorPosition(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

int main() {
    srand(static_cast<unsigned int>(time(0)));
    hideCursor();

    int playerX = WIDTH / 2;
    int score = 0;
    int highScore = 0;
    int speedMs = 90;
    bool gameOver = false;
    bool playAgain = true;

    while (playAgain) {
        vector<Asteroid> asteroids;
        playerX = WIDTH / 2;
        score = 0;
        speedMs = 95;
        gameOver = false;
        system("cls");

        while (!gameOver) {
            // 1. Handle Input
            if (_kbhit()) {
                int key = _getch();
                if (key == 224) { // Arrow keys prefix

                    
                    key = _getch();
                    if (key == 75 && playerX > 1) playerX--;          // Left arrow
                    else if (key == 77 && playerX < WIDTH - 2) playerX++; // Right arrow
                } else {
                    if ((key == 'a' || key == 'A') && playerX > 1) playerX--;
                    else if ((key == 'd' || key == 'D') && playerX < WIDTH - 2) playerX++;
                    else if (key == 27) { // ESC to quit
                        playAgain = false;
                        break;
                    }
                }
            }

            // 2. Spawn new asteroids
            if (rand() % 3 == 0) {
                asteroids.push_back({1 + rand() % (WIDTH - 2), 1});
            }

            // 3. Move asteroids & check collision
            for (int i = 0; i < static_cast<int>(asteroids.size()); ) {
                asteroids[i].y++;

                if (asteroids[i].y == HEIGHT - 2 && asteroids[i].x == playerX) {
                    gameOver = true;
                }

                if (asteroids[i].y >= HEIGHT - 1) {
                    asteroids.erase(asteroids.begin() + i);
                    score++;
                    if (score % 10 == 0 && speedMs > 30) {
                        speedMs -= 5; // Gradually speed up
                    }
                } else {
                    i++;
                }
            }

            // 4. Draw frame
            setCursorPosition(0, 0);
            for (int y = 0; y < HEIGHT; y++) {
                for (int x = 0; x < WIDTH; x++) {
                    if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                        cout << "#";
                    } else if (y == HEIGHT - 2 && x == playerX) {
                        cout << "^"; // Player ship
                    } else {
                        bool isAsteroid = false;
                        for (const auto& a : asteroids) {
                            if (a.x == x && a.y == y) {
                                cout << "*";
                                isAsteroid = true;
                                break;
                            }
                        }
                        if (!isAsteroid) cout << " ";
                    }
                }
                cout << "\n";
            }

            cout << "Score: " << score << "   High Score: " << highScore << "   \n";
            cout << "Controls: A/D or Arrows | ESC: Quit\n";

            Sleep(speedMs);
        }

        if (!playAgain) break;

        if (score > highScore) highScore = score;

        cout << "\n*** GAME OVER ***\n";
        cout << "Final Score: " << score << "\n";
        cout << "Play again? (Y/N): ";

        char choice;
        cin >> choice;
        if (choice != 'y' && choice != 'Y') {
            playAgain = false;
        }
    }

    return 0;
}