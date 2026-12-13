// Simple Snake Game using OOP in C++ (Windows)
// Controls: W A S D to move, X to quit

#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>
using namespace std;

class SnakeGame {
private:
    int width, height;
    int headX, headY;
    int foodX, foodY;
    int score;
    int tailX[100], tailY[100];
    int tailLength;
    char direction;      // 'w', 'a', 's', 'd' or 's' = stop
    bool gameOver;

public:
    SnakeGame() {
        width = 30;
        height = 15;
        headX = width / 2;
        headY = height / 2;
        foodX = rand() % (width - 2) + 1;
        foodY = rand() % (height - 2) + 1;
        score = 0;
        tailLength = 0;
        direction = 'd';
        gameOver = false;
    }

    void draw() {
        system("cls");

        for (int i = 0; i < width; i++) cout << "#";
        cout << endl;

        for (int y = 1; y < height - 1; y++) {
            for (int x = 0; x < width; x++) {
                if (x == 0 || x == width - 1)
                    cout << "#";
                else if (x == headX && y == headY)
                    cout << "O";
                else if (x == foodX && y == foodY)
                    cout << "*";
                else {
                    bool printed = false;
                    for (int i = 0; i < tailLength; i++) {
                        if (tailX[i] == x && tailY[i] == y) {
                            cout << "o";
                            printed = true;
                        }
                    }
                    if (!printed) cout << " ";
                }
            }
            cout << endl;
        }

        for (int i = 0; i < width; i++) cout << "#";
        cout << endl;
        cout << "Score: " << score << endl;
    }

    void input() {
        if (_kbhit()) {
            char key = _getch();
            if (key >= 'A' && key <= 'Z') key = key + 32;   // accept capital letters too
            if (key == 'w' && direction != 's') direction = 'w';
            else if (key == 's' && direction != 'w') direction = 's';
            else if (key == 'a' && direction != 'd') direction = 'a';
            else if (key == 'd' && direction != 'a') direction = 'd';
            else if (key == 'x') gameOver = true;
        }
    }

    void logic() {
        // move the tail: each part follows the one before it
        for (int i = tailLength - 1; i > 0; i--) {
            tailX[i] = tailX[i - 1];
            tailY[i] = tailY[i - 1];
        }
        if (tailLength > 0) {
            tailX[0] = headX;
            tailY[0] = headY;
        }

        // move the head
        if (direction == 'w') headY--;
        else if (direction == 's') headY++;
        else if (direction == 'a') headX--;
        else if (direction == 'd') headX++;

        // hit the wall
        if (headX <= 0 || headX >= width - 1 || headY <= 0 || headY >= height - 1)
            gameOver = true;

        // hit itself
        for (int i = 0; i < tailLength; i++)
            if (tailX[i] == headX && tailY[i] == headY)
                gameOver = true;

        // eat the food
        if (headX == foodX && headY == foodY) {
            score += 10;
            if (tailLength < 99) tailLength++;
            foodX = rand() % (width - 2) + 1;
            foodY = rand() % (height - 2) + 1;
        }
    }

    void run() {
        while (!gameOver) {
            draw();
            input();
            logic();
            Sleep(100);
        }
        cout << "\nGAME OVER! Final Score: " << score << endl;
    }
};

int main() {
    srand(time(0));
    SnakeGame game;
    game.run();
    return 0;
}