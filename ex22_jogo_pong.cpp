
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

const int WIDTH = 60;
const int HEIGHT = 20;
const int WIN_SCORE = 5;

int ballX, ballY;
int ballDirX, ballDirY;

int player1Y = HEIGHT / 2;
int player2Y = HEIGHT / 2;

int score1 = 0;
int score2 = 0;

bool gameOver = false;

void setCursor(int x, int y) {
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void hideCursor() {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(console, &info);
}

void resetBall() {
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;

    ballDirX = (rand() % 2 == 0) ? 1 : -1;
    ballDirY = (rand() % 2 == 0) ? 1 : -1;
}

void draw() {
    setCursor(0, 0);

    cout << "       PONG - TERMINAL EDITION\n";
    cout << "  JOGADOR 1: " << score1
         << "              JOGADOR 2: " << score2 << "\n";

    for (int y = 0; y <= HEIGHT; y++) {
        for (int x = 0; x <= WIDTH; x++) {

            if (y == 0 || y == HEIGHT) {
                cout << "#";
            }
            else if (x == 0 || x == WIDTH) {
                cout << "#";
            }
            else if (x == WIDTH / 2 && y % 2 == 0) {
                cout << "|";
            }
            else if (x == 2 && y >= player1Y - 2 && y <= player1Y + 2) {
                cout << "|";
            }
            else if (x == WIDTH - 2 && y >= player2Y - 2 && y <= player2Y + 2) {
                cout << "|";
            }
            else if (x == ballX && y == ballY) {
                cout << "O";
            }
            else {
                cout << " ";
            }
        }
        cout << "\n";
    }

    cout << "\nJOGADOR 1: W / S";
    cout << "       JOGADOR 2: O / L";
    cout << "\nESC: Sair";
}

void input() {
    if (_kbhit()) {
        char key = _getch();

        if (key == 'w' || key == 'W') {
            if (player1Y > 3) player1Y--;
        }

        if (key == 's' || key == 'S') {
            if (player1Y < HEIGHT - 3) player1Y++;
        }

        if (key == 'o' || key == 'O') {
            if (player2Y > 3) player2Y--;
        }

        if (key == 'l' || key == 'L') {
            if (player2Y < HEIGHT - 3) player2Y++;
        }

        if (key == 27) {
            gameOver = true;
        }
    }
}

void logic() {
    ballX += ballDirX;
    ballY += ballDirY;

    // Colisoes com paredes
    if (ballY <= 1 || ballY >= HEIGHT - 1) {
        ballDirY *= -1;
    }

    // Colisao com jogador 1
    if (ballX == 3 &&
        ballY >= player1Y - 2 &&
        ballY <= player1Y + 2) {

        ballDirX = 1;
    }

    // Colisao com jogador 2
    if (ballX == WIDTH - 3 &&
        ballY >= player2Y - 2 &&
        ballY <= player2Y + 2) {

        ballDirX = -1;
    }

    // Pontuacao
    if (ballX <= 1) {
        score2++;
        resetBall();
    }

    if (ballX >= WIDTH - 1) {
        score1++;
        resetBall();
    }

    if (score1 >= WIN_SCORE || score2 >= WIN_SCORE) {
        gameOver = true;
    }
}

int main() {
    srand((unsigned int)time(0));

    hideCursor();
    resetBall();

    while (!gameOver) {
        draw();
        input();
        logic();

        Sleep(70);
    }

    system("cls");

    cout << "\n============================\n";
    cout << "       FIM DE JOGO!\n";
    cout << "============================\n\n";

    if (score1 >= WIN_SCORE) {
        cout << " JOGADOR 1 VENCEU!\n";
    }
    else if (score2 >= WIN_SCORE) {
        cout << " JOGADOR 2 VENCEU!\n";
    }
    else {
        cout << " Jogo terminado.\n";
    }

    cout << "\nResultado: " << score1 << " - " << score2;
    cout << "\n\nObrigado por jogar!\n";

    system("pause");

    return 0;
}

