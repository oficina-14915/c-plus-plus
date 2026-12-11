
#include <iostream>
#include <windows.h>
#include <conio.h>
#include <chrono>
#include <thread>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

const int WIDTH = 200;
const int HEIGHT = 30;
const int WIN_SCORE = 7;

const float PADDLE_SPEED = 100.0f;
const float INITIAL_SPEED = 100.0f;
const float MAX_SPEED = 150.0f;

float ballX, ballY;
float ballVX, ballVY;

float playerY = HEIGHT / 4.0f;
float computerY = HEIGHT / 2.0f;

int playerScore = 0;
int computerScore = 0;

bool gameOver = false;
bool paused = false;

HANDLE consoleHandle;

void hideCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;

    SetConsoleCursorInfo(consoleHandle, &info);
}

void resetBall(int direction) {
    ballX = WIDTH / 2.0f;
    ballY = HEIGHT / 2.0f;

    float angle = ((rand() % 41) - 20) * 0.01f;

    ballVX = direction * cos(angle) * INITIAL_SPEED;
    ballVY = sin(angle) * INITIAL_SPEED;
}

void input(float dt) {
    if (GetAsyncKeyState('W') & 0x8000) {
        playerY -= PADDLE_SPEED * dt;
    }

    if (GetAsyncKeyState('S') & 0x8000) {
        playerY += PADDLE_SPEED * dt;
    }

    playerY = max(3.0f, min((float)HEIGHT - 3.0f, playerY));
}

float predictBallPosition() {
    if (ballVX <= 0)
        return HEIGHT / 2.0f;

    float time = (WIDTH - 3.0f - ballX) / ballVX;

    float projectedY = ballY + ballVY * time;

    float range = HEIGHT - 2.0f;

    float position = fmod(projectedY - 1.0f, range * 2.0f);

    if (position < 0)
        position += range * 2.0f;

    if (position > range)
        position = range * 2.0f - position;

    return position + 1.0f;
}

void computerAI(float dt) {
    float targetY;

    if (ballVX > 0) {
        targetY = predictBallPosition();
    }
    else {
        targetY = HEIGHT / 2.0f;
    }

    float difference = targetY - computerY;

    float speed = 22.0f;
    float movement = speed * dt;

    if (fabs(difference) > 0.15f) {
        if (difference > 0)
            computerY += min(movement, difference);
        else
            computerY -= min(movement, -difference);
    }

    computerY = max(3.0f, min((float)HEIGHT - 3.0f, computerY));
}

void bounceBall(float paddleY, bool player) {
    float impact = (ballY - paddleY) / 2.5f;

    impact = max(-1.0f, min(1.0f, impact));

    float angle = impact * 0.85f;

    float speed = sqrt(ballVX * ballVX + ballVY * ballVY);

    speed = min(speed + 1.0f, MAX_SPEED);

    if (player) {
        ballVX = cos(angle) * speed;
    }
    else {
        ballVX = -cos(angle) * speed;
    }

    ballVY = sin(angle) * speed;
}

void update(float dt) {

    // Subpassos para evitar atravessar raquetes
    int steps = max(1, (int)ceil(
        max(fabs(ballVX), fabs(ballVY)) * dt / 0.20f
    ));

    float stepTime = dt / steps;

    for (int i = 0; i < steps; i++) {

        ballX += ballVX * stepTime;
        ballY += ballVY * stepTime;

        // Paredes superior e inferior
        if (ballY <= 1.0f) {
            ballY = 1.0f;
            ballVY = fabs(ballVY);
        }

        if (ballY >= HEIGHT - 1.0f) {
            ballY = HEIGHT - 1.0f;
            ballVY = -fabs(ballVY);
        }

        // Raquete do jogador
        if (ballVX < 0 &&
            ballX <= 3.0f &&
            ballX >= 2.0f &&
            fabs(ballY - playerY) <= 2.5f) {

            ballX = 3.1f;
            bounceBall(playerY, true);
        }

        // Raquete do computador
        if (ballVX > 0 &&
            ballX >= WIDTH - 3.0f &&
            ballX <= WIDTH - 2.0f &&
            fabs(ballY - computerY) <= 2.5f) {

            ballX = WIDTH - 3.1f;
            bounceBall(computerY, false);
        }

        // Pontuacao
        if (ballX < 1.0f) {
            computerScore++;
            resetBall(-1);
        }

        if (ballX > WIDTH - 1.0f) {
            playerScore++;
            resetBall(1);
        }

        if (playerScore >= WIN_SCORE ||
            computerScore >= WIN_SCORE) {

            gameOver = true;
            return;
        }
    }
}

void draw(string jogador) {
    string screen;

    screen += "              P O N G   -   SMOOTH EDITION\n";

    screen += "       " + jogador + ": " + to_string(playerScore);
    screen += "                  COMPUTADOR: " + to_string(computerScore) + "\n\n";

    for (int y = 0; y <= HEIGHT; y++) {

        for (int x = 0; x <= WIDTH; x++) {

            if (y == 0 || y == HEIGHT) {
                screen += "#";
            }
            else if (x == 0 || x == WIDTH) {
                screen += "#";
            }
            else if (x == WIDTH / 2 && y % 2 == 0) {
                screen += "|";
            }
            else if (x == 2 && fabs(y - playerY) <= 2.0f) {
                screen += "|";
            }
            else if (x == WIDTH - 2 && fabs(y - computerY) <= 2.0f) {
                screen += "|";
            }
            else if (x == (int)round(ballX) &&
                     y == (int)round(ballY)) {
                screen += "O";
            }
            else {
                screen += " ";
            }
        }

        screen += "\n";
    }

    screen += "\n  W / S - MOVIMENTO       P - PAUSA       ESC - SAIR\n";

    if (paused) {
        screen += "\n";
        screen += "             =========================\n";
        screen += "                    JOGO PAUSADO\n";
        screen += "                PRESSIONA P PARA VOLTAR\n";
        screen += "             =========================\n";
    }
    else {
        screen += "  Primeiro a chegar aos 5 pontos vence!\n";
    }

    COORD position = {0, 0};

    SetConsoleCursorPosition(consoleHandle, position);

    DWORD written;

    WriteConsoleA(
        consoleHandle,
        screen.c_str(),
        (DWORD)screen.size(),
        &written,
        NULL
    );
}

int main() {
    string jogador;

    cout << "Jogador1(nome): ";
    cin >> jogador;

    srand((unsigned int)time(0));

    consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

    hideCursor();

    resetBall(rand() % 2 == 0 ? 1 : -1);

    using clock = chrono::steady_clock;

    auto previousTime = clock::now();

    bool pWasDown = false;

    while (!gameOver) {

        auto currentTime = clock::now();

        float dt = chrono::duration<float>(
            currentTime - previousTime
        ).count();

        previousTime = currentTime;

        // Pausa com P
        bool pDown = (GetAsyncKeyState('P') & 0x8000) != 0;

        if (pDown && !pWasDown) {
            paused = !paused;
        }

        pWasDown = pDown;

        // Sair com ESC
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
            gameOver = true;
            break;
        }

        if (!paused) {

            dt = min(dt, 0.03f);

            input(dt);
            computerAI(dt);
            update(dt);
        }

        draw(jogador);

        this_thread::sleep_for(chrono::milliseconds(16));
    }

    system("cls");

    cout << "\n================================\n";
    cout << "           FIM DE JOGO!\n";
    cout << "================================\n\n";

    if (playerScore >= WIN_SCORE) {
        cout << "       PARABENS! VENCESTE!\n";
    }
    else if (computerScore >= WIN_SCORE) {
        cout << "       O COMPUTADOR VENCEU!\n";
    }
    else {
        cout << "          JOGO TERMINADO.\n";
    }

    cout << "\n       RESULTADO: "
         << playerScore << " - " << computerScore << "\n\n";

    system("pause");

    return 0;
}
