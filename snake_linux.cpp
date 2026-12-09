
#include <conio.h>
#include <windows.h>
#include <iostream>
#include <string>
#include <deque>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    const int W = 30, H = 15;
    srand(time(0));

    deque<pair<int,int>> snake = {{W / 2, H / 2}};
    pair<int,int> food = {rand() % W, rand() % H};
    int dx = 1, dy = 0, score = 0;

    while (true) {
        if (_kbhit()) {
            int key = _getch();
            if (key == 'w' && dy == 0) { dx = 0; dy = -1; }
            if (key == 's' && dy == 0) { dx = 0; dy = 1; }
            if (key == 'a' && dx == 0) { dx = -1; dy = 0; }
            if (key == 'd' && dx == 0) { dx = 1; dy = 0; }
        }

        pair<int,int> head = {snake.front().first + dx, snake.front().second + dy};

        bool dead = head.first < 0 || head.first >= W || head.second < 0 || head.second >= H;
        for (auto& part : snake) if (part == head) dead = true;
        if (dead) break;

        snake.push_front(head);
        if (head == food) { score++; food = {rand() % W, rand() % H}; }
        else snake.pop_back();

       // Generacja klatki jako string
        string screen = string(W + 2, '#') + "\n";
        for (int y = 0; y < H; y++) {
            screen += '#';
            for (int x = 0; x < W; x++) {
                char c = ' ';
                if (make_pair(x, y) == food) c = '*';
                for (auto& part : snake) if (part == make_pair(x, y)) c = 'O';
                screen += c;
            }
            screen += "#\n";
        }
        screen += string(W + 2, '#') + "\nScore: " + to_string(score) + "\n";

        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), {0, 0});  // to generuje klatkężeby nie migało tak bardzo jak to możliwe
        cout << screen;
        Sleep(120);   // szybkość
    }

    cout << "\nGame over! Press any key.";
    _getch();
}