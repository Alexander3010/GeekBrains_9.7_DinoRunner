#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <thread>
#include <atomic>
#include <mutex>
#include <string>

using namespace std;

const int WIDTH = 15;

atomic<bool> gameOver(false);
atomic<int> obstaclePos(WIDTH - 1);
atomic<int> score(0);
atomic<bool> isJumping(false);

mutex drawMutex;

string matrix[][WIDTH]{ // наше поле
    {"----------------"},
    {},
    {},
    {"D"," "," "," "," "," "," "," "," "," "," "," "," "," "},
    {"#","#","#","#","#","#","#","#","#","#","#","#","#","#","#"},
    {"Your score:"}
};

void Draw() {
    while (!gameOver) {
        {
            lock_guard<mutex> lock(drawMutex);
            
            system("cls");

            for (int i = 0; i < 6; i++)
            {
                cout << "\n";
                for(int j = 0; j < 15;j++)
                    cout << matrix[i][j];
            }
        }
        this_thread::sleep_for(chrono::milliseconds(50));
    }
}

void Input() {
    while (!gameOver) {
        if (_kbhit()) {
            char key = _getch();
            if ((key == ' ' || key == 'w') && !isJumping) {
                isJumping = true;
            }
            if (key == 'q') {
                gameOver = true;
            }
        }
        this_thread::sleep_for(chrono::milliseconds(10));
    }
}

void RoadLogic() {
    while (!gameOver) {
        // Движение препятствия
        obstaclePos--;
        if (obstaclePos < 0) { // если препятсвие дошло до конца, сбрасываем его позицию и увеличиваем очки игрока
            obstaclePos = 15 - 1;
            score++;
            matrix[5][1] = to_string(score);
        }
        matrix[3][obstaclePos+1] = " ";
        matrix[3][obstaclePos] = "X";
        this_thread::sleep_for(chrono::milliseconds(500));
    }
}

void JumpLogic() {
    // просто меняем ряд D динозавра если игрок нажал прыжок
    while (!gameOver) {
        if (isJumping && matrix[2][0] != "D") // если он уже в "воздухе", то спускаем на ряд ниже
        {
            matrix[3][0] = "";
            matrix[2][0] = "D";
        }
        else
        {
            matrix[2][0] = "";
            matrix[3][0] = "D";
            isJumping = false;
        }
        this_thread::sleep_for(chrono::milliseconds(500));
    }
}

void CollisionLogic() {
    while (!gameOver) {
        // Проверка столкновения
        if (obstaclePos == 0 && !isJumping) { // игрок не в воздухе и препятствие на позиции игрока
            gameOver = true;
            lock_guard<mutex> lock(drawMutex);
            cout << "\nGame Over! Final Score: " << score << "\n";
        }
        this_thread::sleep_for(chrono::milliseconds(10));
    }
}

int main() {
    srand(time(0));
    
    cout << "Dino Game - MultiThread Version" << "\n";
    cout << "Press SPACE or W to jump" << "\n";
    cout << "Press Q to quit" << "\n";
    cout << "Starting in 3 seconds..." << "\n";
    
    this_thread::sleep_for(chrono::seconds(3));
    
    // Запускаем все потоки
    thread drawThread(Draw);
    thread inputThread(Input);
    thread roadThread(RoadLogic);
    thread jumpThread(JumpLogic);
    thread collisionThread(CollisionLogic);
    
    // Ждем завершения всех потоков
    drawThread.join();
    inputThread.join();
    roadThread.join();
    jumpThread.join();
    collisionThread.join();
    
    cout << "Game finished! Press any key to exit...";
    _getch();
    
    return 0;
}