
#include <conio.h>

#include <iostream>
#include <windows.h>
#include <fstream>
#include <chrono>

using namespace std;
#pragma once
#include <windows.h>
#include<iostream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;
const int MAX_SNAKE_SIZE = 1000;
int snakeBody[MAX_SNAKE_SIZE][2] = { 0 };
int snakeLength = 1;
const int MAX_SIZE = 400;
int foodX = -1, foodY = -1;



void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void myRect(int x1, int y1, int x2, int y2, int X, int Y, int Z) {
    HWND console_handle = GetConsoleWindow();
    HDC device_context = GetDC(console_handle);
    HPEN pen = CreatePen(PS_SOLID, 2, RGB(X, Y, Z));
    SelectObject(device_context, pen);
    HBRUSH brush = ::CreateSolidBrush(RGB(X, Y, Z));
    SelectObject(device_context, brush);
    Rectangle(device_context, x1, y1, x2, y2);
    ReleaseDC(console_handle, device_context);
    DeleteObject(pen);
    DeleteObject(brush);
}

void myEllipse(int x1, int y1, int x2, int y2, int R, int G, int B) {
    HWND console_handle = GetConsoleWindow();
    HDC device_context = GetDC(console_handle);
    HPEN pen = CreatePen(PS_SOLID, 2, RGB(R, G, B));
    SelectObject(device_context, pen);
    HBRUSH brush = ::CreateSolidBrush(RGB(R, G, B));
    SelectObject(device_context, brush);
    Ellipse(device_context, x1, y1, x2, y2);
    ReleaseDC(console_handle, device_context);
    DeleteObject(pen);
    DeleteObject(brush);
}



void myLine3(int x1, int y1, int x2, int y2, int R, int G, int B) //use three 3 integers if you want colored lines.
{
    HWND console_handle = GetConsoleWindow();
    HDC device_context = GetDC(console_handle);

    //change the color by changing the values in RGB (from 0-255) to get shades of gray. For other colors use 3 integers for colors.
    HPEN pen = CreatePen(PS_SOLID, 3, RGB(R, G, B)); //2 is the width of the pen
    SelectObject(device_context, pen);
    MoveToEx(device_context, x1, y1, NULL);
    LineTo(device_context, x2, y2);
    ReleaseDC(console_handle, device_context);
    DeleteObject(pen);
}
void myRect1(int x1, int y1, int x2, int y2, int R, int G, int B)
{
    HWND console_handle = GetConsoleWindow();
    HDC device_context = GetDC(console_handle);

    //change the color by changing the values in RGB (from 0-255)
    HPEN pen = CreatePen(PS_SOLID, 2, RGB(0, 0, 255));
    SelectObject(device_context, pen);
    HBRUSH brush = ::CreateSolidBrush(RGB(169, 169, 169)); //Fill color can also be passed as parameter to the function!!!

    SelectObject(device_context, brush);

    Rectangle(device_context, x1, y1, x2, y2);
    ReleaseDC(console_handle, device_context);
    DeleteObject(pen);
    DeleteObject(brush);
}


bool isCursorKeyPressed(int& whichKey) {
    char key;
    key = GetAsyncKeyState(37);
    if (key == 1) { whichKey = 1; return true; }
    key = GetAsyncKeyState(38);
    if (key == 1) { whichKey = 3; return true; }
    key = GetAsyncKeyState(39);
    if (key == 1) { whichKey = 2; return true; }
    key = GetAsyncKeyState(40);
    if (key == 1) { whichKey = 4; return true; }
    key = GetAsyncKeyState('A');
    if (key == 1)
    {
        whichKey = 6;   // 6 to Swap the the candies left A key is pressed
        return true;
    }
    key = GetAsyncKeyState('W');
    if (key == 1)
    {
        whichKey = 7;   // 7 to Swap the the candies up W key is pressed
        return true;
    }
    key = GetAsyncKeyState('D');
    if (key == 1)
    {
        whichKey = 8;   // 8 to Swap the the candies right D key is pressed
        return true;
    }
    key = GetAsyncKeyState('S');
    if (key == 1)
    {
        whichKey = 9;   // 9 to Swap the the candies Down s key is pressed
        return true;
    }
    return false;
    return false;
}


int R[7] = { 255, 0, 0, 160, 255, 135, 152, };
int G[7] = { 0, 255, 0, 32, 182, 206, 251 };
int B[7] = { 0, 0, 255, 240, 193, 235, 152 };
string colorNames[] = { "Red", "Green", "Blue", "Purple", " Pink", "L Blue",
                       " Pear" };

// Function to check if a cursor key is pressed
bool isCursorKeyPressed1(int& whichKey) {
    if (GetAsyncKeyState(VK_LEFT) & 0x8000) { whichKey = 1; return true; }
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000) { whichKey = 2; return true; }
    return false;
}

// Draw rectangle with specified color
void myRect2(int x1, int y1, int x2, int y2, int R, int G, int B) {
    HWND console_handle = GetConsoleWindow();
    HDC device_context = GetDC(console_handle);

    HPEN pen = CreatePen(PS_SOLID, 2, RGB(R, G, B));
    SelectObject(device_context, pen);
    HBRUSH brush = CreateSolidBrush(RGB(R, G, B));

    SelectObject(device_context, brush);
    Rectangle(device_context, x1, y1, x2, y2);

    ReleaseDC(console_handle, device_context);
    DeleteObject(pen);
    DeleteObject(brush);
}

// Center text on the console
void printCentered(string text, int y) {
    int width = 115; // Assuming console width of 80 characters
    int x = (width - text.length()) / 2;
    COORD pos = { (SHORT)x, (SHORT)y };
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(hConsole, pos);
    cout << text;
}
void drawChooseSnake() {
    int colorR = 250, colorG = 0, colorB = 0;

    // Letter C
    myRect(250, 100, 280, 105, colorR, colorG, colorB); // Top
    myRect(250, 100, 255, 150, colorR, colorG, colorB); // Left
    myRect(250, 145, 280, 150, colorR, colorG, colorB); // Bottom

    myLine3(250, 250, 225, 270, 100, 100, 100);
    myLine3(225, 270, 250, 290, 100, 100, 100);

    // Letter H
    myRect(290, 100, 295, 150, colorR, colorG, colorB); // Left vertical
    myRect(310, 100, 315, 150, colorR, colorG, colorB); // Right vertical
    myRect(290, 120, 315, 125, colorR, colorG, colorB); // Middle horizontal

    // Letter O
    myRect(330, 100, 335, 150, colorR, colorG, colorB); // Left vertical
    myRect(350, 100, 355, 150, colorR, colorG, colorB); // Right vertical
    myRect(335, 100, 350, 105, colorR, colorG, colorB); // Top
    myRect(335, 145, 350, 150, colorR, colorG, colorB); // Bottom

    // Letter O (repeat)
    myRect(370, 100, 375, 150, colorR, colorG, colorB); // Left vertical
    myRect(390, 100, 395, 150, colorR, colorG, colorB); // Right vertical
    myRect(375, 100, 390, 105, colorR, colorG, colorB); // Top
    myRect(375, 145, 390, 150, colorR, colorG, colorB); // Bottom

    // Letter S
    myRect(410, 100, 440, 105, colorR, colorG, colorB); // Top
    myRect(410, 100, 415, 125, colorR, colorG, colorB); // Left top
    myRect(410, 120, 440, 125, colorR, colorG, colorB); // Middle
    myRect(435, 125, 440, 150, colorR, colorG, colorB); // Right bottom
    myRect(410, 145, 440, 150, colorR, colorG, colorB); // Bottom

    // Letter E
    myRect(460, 100, 465, 150, colorR, colorG, colorB); // Left vertical
    myRect(460, 100, 485, 105, colorR, colorG, colorB); // Top
    myRect(460, 120, 480, 125, colorR, colorG, colorB); // Middle
    myRect(460, 145, 485, 150, colorR, colorG, colorB); // Bottom

    // Space between "CHOOSE" and "SNAKE" is implicit in the coordinates.

    // Letter S
    myRect(520, 100, 550, 105, colorR, colorG, colorB); // Top
    myRect(520, 100, 525, 125, colorR, colorG, colorB); // Left top
    myRect(520, 120, 550, 125, colorR, colorG, colorB); // Middle
    myRect(545, 125, 550, 150, colorR, colorG, colorB); // Right bottom
    myRect(520, 145, 550, 150, colorR, colorG, colorB); // Bottom

    // Letter N
    myRect(570, 100, 575, 150, colorR, colorG, colorB); // Left vertical
    myLine3(572, 100, 595, 147, colorR, colorG, colorB); // Diagonal
    myRect(595, 100, 600, 150, colorR, colorG, colorB); // Right vertical

    // Letter A
    myRect(620, 100, 625, 150, colorR, colorG, colorB); // Left vertical
    myRect(640, 100, 645, 150, colorR, colorG, colorB); // Right vertical
    myRect(625, 100, 640, 105, colorR, colorG, colorB); // Top
    myRect(625, 120, 640, 125, colorR, colorG, colorB); // Middle
    // Left vertical of K
    myRect(660, 100, 665, 150, colorR, colorG, colorB);

    myLine3(665, 125, 690, 100, colorR, colorG, colorB);  // First upper diagonal line
    myLine3(690, 100, 691, 102, colorR, colorG, colorB);  // Second line to make it double-thick
    myLine3(665, 128, 690, 103, colorR, colorG, colorB);

    // Lower diagonal (double-thick)
    myLine3(665, 125, 690, 145, colorR, colorG, colorB);
    myLine3(690, 145, 691, 146, colorR, colorG, colorB);
    myLine3(665, 128, 690, 148, colorR, colorG, colorB);


    // Letter E
    myRect(710, 100, 715, 150, colorR, colorG, colorB);
    myRect(710, 100, 735, 105, colorR, colorG, colorB);
    myRect(710, 120, 730, 125, colorR, colorG, colorB);
    myRect(710, 145, 735, 150, colorR, colorG, colorB);


    //myLine3(250, 250, 225, 270, 100, 100, 100);
    //myLine3(225, 270, 250, 290, 100, 100, 100);

    myLine3(735, 250, 760, 270, 100, 100, 100);
    myLine3(760, 270, 735, 290, 100, 100, 100);
}

bool checkFoodCollision(int x, int y) {
    return (x >= foodX - 10 && x <= foodX + 10 && y >= foodY && y - 10 <= foodY + 10);
}


void updateSnake(int& x, int& y, int& W) {
    static int currentDirection = 0; // Tracks the current direction

    // Prevent 180-degree turns
    if ((currentDirection == 1 && W == 2) || (currentDirection == 2 && W == 1) || // Left <-> Right
        (currentDirection == 3 && W == 4) || (currentDirection == 4 && W == 3)) { // Up <-> Down
        W = currentDirection; // Ignore the invalid input and continue in the current direction
    }
    else {
        currentDirection = W; // Update to the new direction
    }

    // Update the snake's body positions
    for (int i = snakeLength - 1; i > 0; --i) {
        snakeBody[i][0] = snakeBody[i - 1][0];
        snakeBody[i][1] = snakeBody[i - 1][1];
    }

    // Update the snake's head based on the direction
    if (currentDirection == 1 || currentDirection == 6)
        snakeBody[0][0] -= 5;
    else if (currentDirection == 2 || currentDirection == 8)
        snakeBody[0][0] += 5;
    else if (currentDirection == 3 || currentDirection == 7)
        snakeBody[0][1] -= 5;
    else if (currentDirection == 4 || currentDirection == 9)
        snakeBody[0][1] += 5;

    // Update the head's coordinates
    x = snakeBody[0][0];
    y = snakeBody[0][1];
}


void renderSnake(int X, int Y, int Z) {
    for (int i = 0; i < snakeLength; ++i) {
        myRect(snakeBody[i][0], snakeBody[i][1], snakeBody[i][0] + 7, snakeBody[i][1] + 7, X, Y, Z);
    }
}



bool checkSelfCollision() {
    for (int i = 1; i < snakeLength; ++i) {
        if (snakeBody[0][0] == snakeBody[i][0] && snakeBody[0][1] == snakeBody[i][1]) {
            return true;
        }
    }
    return false;
}

bool checkCollision(int x, int y) {
    // Level 1 boundaries
    int rect1_left = 300, rect1_top = 120, rect1_right = 650, rect1_bottom = 360;
    int wall1_x = 400, wall1_y1 = 140, wall1_y2 = 220;
    int wall2_x = 540, wall2_y1 = 140, wall2_y2 = 220;

    // Check boundary collision
    if (x < rect1_left + 4 || x > rect1_right - 4 || y < rect1_top + 4 || y > rect1_bottom - 4) {
        return true;
    }

    // Check wall collisions
    if ((x >= wall1_x - 4 && x <= wall1_x + 4 && y >= wall1_y1 && y <= wall1_y2) ||
        (x >= wall2_x - 4 && x <= wall2_x + 4 && y >= wall2_y1 && y <= wall2_y2)) {
        return true;
    }

    return false;
}

bool checkCollision2(int x, int y) {
    // Level 2 boundaries
    int rect1_left = 300, rect1_top = 120, rect1_right = 650, rect1_bottom = 360;
    int wall1_x1 = 360, wall1_y = 140, wall1_x2 = 490;
    int wall2_x1 = 360, wall2_y = 300, wall2_x2 = 490;
    int wall3_x = 490, wall3_y1 = 140, wall3_y2 = 300;

    // Check boundary collision
    if (x < rect1_left + 4 || x > rect1_right - 4 || y < rect1_top + 4 || y > rect1_bottom - 4) {
        return true;
    }

    // Check wall collisions
    if ((x >= wall1_x1 && x <= wall1_x2 && y >= wall1_y - 4 && y <= wall1_y + 4) || // Horizontal wall 1
        (x >= wall2_x1 && x <= wall2_x2 && y >= wall2_y - 4 && y <= wall2_y + 4) || // Horizontal wall 2
        (x >= wall3_x - 4 && x <= wall3_x + 4 && y >= wall3_y1 && y <= wall3_y2)) { // Vertical wall
        return true;
    }

    return false;
}

bool checkCollision3(int x, int y) {
    // Level 3 boundaries
    int rect1_left = 300, rect1_top = 120, rect1_right = 650, rect1_bottom = 360;
    int wall1_x1 = 350, wall1_y = 150, wall1_x2 = 600;
    int wall2_x1 = 350, wall2_y = 330, wall2_x2 = 600;
    int wall3_x = 400, wall3_y1 = 180, wall3_y2 = 300;
    int wall4_x = 550, wall4_y1 = 180, wall4_y2 = 300;


    // Check boundary collision
    if (x < rect1_left + 4 || x > rect1_right - 4 || y < rect1_top + 4 || y > rect1_bottom - 4) {
        return true;
    }

    // Check wall collisions
    if ((x >= wall1_x1 && x <= wall1_x2 && y >= wall1_y - 4 && y <= wall1_y + 4) || // Top horizontal wall
        (x >= wall2_x1 && x <= wall2_x2 && y >= wall2_y - 4 && y <= wall2_y + 4) || // Bottom horizontal wall
        (x >= wall3_x - 4 && x <= wall3_x + 4 && y >= wall3_y1 && y <= wall3_y2) || // Left vertical wall
        (x >= wall4_x - 4 && x <= wall4_x + 4 && y >= wall4_y1 && y <= wall4_y2)) { // Center vertical wal
        return true;
    }

    return false;
}

bool checkCollision4(int x, int y, int x1[], int y1[], int x2[], int y2[], int Walls, int i) {
    int rect1_left = 300, rect1_top = 120, rect1_right = 650, rect1_bottom = 360;
    int line1_x1 = 360, line1_y1 = 120, line1_x2 = 360, line1_y2 = 200;
    int line2_x1 = 590, line2_y1 = 280, line2_x2 = 590, line2_y2 = 358;
    int line3_x1 = 300, line3_y1 = 280, line3_x2 = 360, line3_y2 = 280;
    int line4_x1 = 590, line4_y1 = 200, line4_x2 = 648, line4_y2 = 200;



    if (x < rect1_left + 4 || x > rect1_right - 4 || y < rect1_top + 4 || y > rect1_bottom - 4) {
        return true;
    }
    for (int i = 0; i < Walls; i++)
    {
        if (x1[i] < x2[i] && y1[i] == y2[i])
        {
            if (x >= x1[i] && x <= x2[i] && y <= y1[i] + 4 && y >= y1[i] - 4)
                return true;
        }
        else if (x1[i] > x2[i] && y1[i] == y2[i])
        {
            if (x >= x2[i] && x <= x1[i] && y <= y1[i] + 4 && y >= y1[i] - 4)
                return true;
        }
        else if (x1[i] == x2[i] && y1[i] < y2[i])
        {
            if (x >= x1[i] - 4 && x <= x1[i] + 4 && y >= y1[i] && y <= y2[i])
                return true;
        }
        else if (x1[i] == x2[i] && y1[i] > y2[i])
        {
            if (x >= x1[i] - 4 && x <= x1[i] + 4 && y <= y1[i] && y >= y2[i])
                return true;
        }
        else if (x1[i] == x2[i] && y1[i] == y2[i])
        {
            if (x >= x1[i] - 4 && x <= x1[i] + 4 && y <= y1[i] + 4 && y >= y1[i] - 4)
                return true;
        }


    }
    return false;
}

void spawnFood() {
    int validPosition = 0; // Using int instead of bool as per your preference.

    while (!validPosition) {
        foodX = 300 + rand() % (650 - 300 - 10); // Random X within level 1 boundary
        foodY = 120 + rand() % (360 - 120 - 10); // Random Y within level 1 boundary

        // Check if the position collides with any walls or boundaries
        if (!checkCollision(foodX, foodY)) {
            validPosition = 1; // Valid position found
        }
    }
}

void spawnFood2() {
    int validPosition = 0; // Using int instead of bool as per your preference.

    while (!validPosition) {
        foodX = 300 + rand() % (650 - 300 - 10); // Random X within level 2 boundary
        foodY = 120 + rand() % (360 - 120 - 10); // Random Y within level 2 boundary

        // Check if the position collides with any walls or boundaries
        if (!checkCollision2(foodX, foodY)) {
            validPosition = 1; // Valid position found
        }
    }
}

void spawnFood3() {
    int validPosition = 0; // Using int instead of bool as per your preference.

    while (!validPosition) {
        foodX = 300 + rand() % (650 - 300 - 10); // Random X within level 3 boundary
        foodY = 120 + rand() % (360 - 120 - 10); // Random Y within level 3 boundary

        // Check if the position collides with any walls or boundaries
        if (!checkCollision3(foodX, foodY)) {
            validPosition = 1; // Valid position found
        }
    }
}




int screenWidth = 650;
int screenHeight = 500;


void spawnFoodI() {
    foodX = rand() % (screenWidth - 10);
    foodY = rand() % (screenHeight - 10);
}

bool checkFoodCollisionI(int x, int y) {
    return (x >= foodX - 10 && x <= foodX + 10 && y >= foodY && y - 10 <= foodY + 10);
}

void updateSnakeInfinite(int& x, int& y, int W) {
    static int currentDirection = 0; // Tracks the current direction

    // Prevent 180-degree turns
    if ((currentDirection == 1 && W == 2) || (currentDirection == 2 && W == 1) || // Left <-> Right
        (currentDirection == 3 && W == 4) || (currentDirection == 4 && W == 3)) { // Up <-> Down
        W = currentDirection; // Ignore invalid input and continue in the current direction
    }
    else {
        currentDirection = W; // Update to the new direction
    }

    // Update the snake's body positions
    for (int i = snakeLength - 1; i > 0; --i) {
        snakeBody[i][0] = snakeBody[i - 1][0];
        snakeBody[i][1] = snakeBody[i - 1][1];
    }

    // Update the snake's head based on the direction
    if (currentDirection == 1) { // Left
        snakeBody[0][0] -= 10;
    }
    else if (currentDirection == 2) { // Right
        snakeBody[0][0] += 10;
    }
    else if (currentDirection == 3) { // Up
        snakeBody[0][1] -= 10;
    }
    else if (currentDirection == 4) { // Down
        snakeBody[0][1] += 10;
    }

    // Update the head's coordinates
    x = snakeBody[0][0];
    y = snakeBody[0][1];

    // Screen wrapping for the head
    if (x >= screenWidth) {
        x = 0;  // Wrap around to the left
    }
    else if (x < 0) {
        x = screenWidth - 10;  // Wrap around to the right
    }

    if (y >= screenHeight) {
        y = 0;  // Wrap around to the top
    }
    else if (y < 0) {
        y = screenHeight - 10;  // Wrap around to the bottom
    }

    // Update the body after head movement and wrapping
    for (int i = 0; i < snakeLength; ++i) {
        if (snakeBody[i][0] >= screenWidth) {
            snakeBody[i][0] = 0;
        }
        else if (snakeBody[i][0] < 0) {
            snakeBody[i][0] = screenWidth - 10;
        }

        if (snakeBody[i][1] >= screenHeight) {
            snakeBody[i][1] = 0;
        }
        else if (snakeBody[i][1] < 0) {
            snakeBody[i][1] = screenHeight - 10;
        }
    }
}




void renderSnakeI(int X, int Y, int Z) {
    for (int i = 0; i < snakeLength; ++i) {
        myRect(snakeBody[i][0], snakeBody[i][1], snakeBody[i][0] + 7, snakeBody[i][1] + 7, X, Y, Z);
    }
}

bool checkSelfCollisionI() {
    for (int i = 1; i < snakeLength; ++i) {
        if (snakeBody[0][0] == snakeBody[i][0] && snakeBody[0][1] == snakeBody[i][1]) {
            return true;
        }
    }
    return false;
}
void drawLevel(int level, int X, int Y, int Z) {
    // Draw the outer boundary of the level
    myRect1(300, 120, 650, 360, X, Y, Z);

    // Level 1: Basic walls
    if (level == 1) {
        myLine3(400, 140, 400, 220, 200, 50, 50); // Vertical wall near the left
        myLine3(540, 140, 540, 220, 200, 50, 50); // Vertical wall ne
    }

    // Level 2: Additional walls
    if (level == 2) {
        myLine3(360, 140, 490, 140, 50, 50, 200); // Horizontal wall in the upper section
        myLine3(360, 300, 490, 300, 50, 50, 200); // Horizontal wall in the lower section
        myLine3(490, 140, 490, 300, 50, 50, 200); // Vertical wall in the center

    }

    // Level 3: More complex walls
    if (level == 3) {
        myLine3(350, 150, 600, 150, 50, 50, 200); // Horizontal wall near the top
        myLine3(350, 330, 600, 330, 50, 50, 200); // Horizontal wall near the bottom
        myLine3(400, 180, 400, 300, 50, 50, 200); // Vertical wall on the left side
        myLine3(550, 180, 550, 300, 50, 50, 200); // Vertical wall on the right side
        // myLine3(475, 200, 475, 280, 50, 50, 200); // Small vertical wall in the center
    }
}



void updateSnakeC(int& x, int& y, int W, int speed) {


    static int currentDirection = 0; // Tracks the current direction

    // Prevent 180-degree turns
    if ((currentDirection == 1 && W == 2) || (currentDirection == 2 && W == 1) || // Left <-> Right
        (currentDirection == 3 && W == 4) || (currentDirection == 4 && W == 3) ||
        (currentDirection == 6 && W == 8) || (currentDirection == 8 && W == 6) || // Left <-> Right
        (currentDirection == 9 && W == 7) || (currentDirection == 7 && W == 9)) { // Up <-> Down
        W = currentDirection; // Ignore the invalid input and continue in the current direction
    }
    else {
        currentDirection = W; // Update to the new direction
    }

    // Update the snake's body positions
    for (int i = snakeLength - 1; i > 0; --i) {
        snakeBody[i][0] = snakeBody[i - 1][0];
        snakeBody[i][1] = snakeBody[i - 1][1];
    }

    // Update the snake's head based on the direction
    if (currentDirection == 1 || currentDirection == 6)
        snakeBody[0][0] -= speed;
    else if (currentDirection == 2 || currentDirection == 8)
        snakeBody[0][0] += speed;
    else if (currentDirection == 3 || currentDirection == 7)
        snakeBody[0][1] -= speed;
    else if (currentDirection == 4 || currentDirection == 9)
        snakeBody[0][1] += speed;

    // Update the head's coordinates
    x = snakeBody[0][0];
    y = snakeBody[0][1];
}



void spawnFood4(int x1[], int y1[], int x2[], int y2[], int Walls) {
    bool validPosition = false;
    while (!validPosition) {

        foodX = 320 + rand() % (630 - 320);
        foodY = 140 + rand() % (340 - 140);

        validPosition = true;


        for (int i = 0; i < Walls; i++) {
            if (x1[i] < x2[i] && y1[i] == y2[i]) {
                // Horizontal line
                if (foodX >= x1[i] - 15 && foodX <= x2[i] + 15 &&
                    foodY >= y1[i] - 10 && foodY <= y1[i] + 10) {
                    validPosition = false;
                    break;
                }
            }
            else if (x1[i] > x2[i] && y1[i] == y2[i]) {
                // Horizontal line (reversed)
                if (foodX >= x2[i] - 15 && foodX <= x1[i] + 15 &&
                    foodY >= y1[i] - 10 && foodY <= y1[i] + 10) {
                    validPosition = false;
                    break;
                }
            }
            else if (x1[i] == x2[i] && y1[i] < y2[i]) {
                // Vertical line
                if (foodX >= x1[i] - 10 && foodX <= x1[i] + 10 &&
                    foodY >= y1[i] - 15 && foodY <= y2[i] + 15) {
                    validPosition = false;
                    break;
                }
            }
            else if (x1[i] == x2[i] && y1[i] > y2[i]) {
                // Vertical line (reversed)
                if (foodX >= x1[i] - 10 && foodX <= x1[i] + 10 &&
                    foodY >= y2[i] - 15 && foodY <= y1[i] + 15) {
                    validPosition = false;
                    break;
                }
            }
        }
    }
}


void centerText(int y, const string& text) {
    int screenWidth = 80;
    int textLength = text.length();
    int x = (screenWidth - textLength) / 2;
    gotoxy(x, y);
    cout << text;
}


void drawBorder(int left, int top, int right, int bottom, char borderChar = '#') {
    for (int x = left; x <= right; ++x) {
        gotoxy(x, top);
        cout << borderChar;
        gotoxy(x, bottom);
        cout << borderChar;
    }
    for (int y = top; y <= bottom; ++y) {
        gotoxy(left, y);
        cout << borderChar;
        gotoxy(right, y);
        cout << borderChar;
    }
}



void gameOver(int score) {
    system("CLS");

    printCentered("Skill Issue !", 7);
    printCentered("Aura: " + to_string(score), 8);
    printCentered("Press enter to return to the menu.", 9);
    cin.ignore();
    cin.get();
}

#include <windows.h>

void setConsoleColor(int red, int green, int blue) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    if (hConsole == INVALID_HANDLE_VALUE) {
        return; // Error handling
    }

    // Convert RGB to a 4-bit color approximation (console supports limited colors)
    int colorCode = 0;
    if (red > 128) colorCode |= FOREGROUND_RED;
    if (green > 128) colorCode |= FOREGROUND_GREEN;
    if (blue > 128) colorCode |= FOREGROUND_BLUE;

    // Add intensity for brighter colors
    if (red > 200 || green > 200 || blue > 200) {
        colorCode |= FOREGROUND_INTENSITY;
    }

    // Set the console text attribute
    SetConsoleTextAttribute(hConsole, colorCode);
}




int mainMenu() {
    int m = 1; // Initialize selected menu option to the first option
    const int menuOptions = 5; // Total menu options (including "Exit")
    int key; // Variable to store key input

    while (true) {
        system("CLS");

        // Display menu header
        setConsoleColor(255, 0,0);
        cout << "\n\n\n\n\n                   ";

        printCentered("HUNGRY PYTHON (BrAiN RoT Edition)", 6);
        cout << "\n                           \n";
        printCentered("Use arrow keys ", 8);
        setConsoleColor(255, 255, 255);

        // Display menu options
        for (int i = 1; i <= menuOptions; i++) {
            string optionText;
            if (i == 1) optionText = " Marathon Style";
            else if (i == 2) optionText = "  Level Style";
            else if (i == 3) optionText = " Creative style";
            else if (i == 4) optionText = "  max rizz";
            else if (i == 5) optionText = " Exit";

            if (i == m) {
                // Highlight selected option
                setConsoleColor(0, 0, 255); // Use a distinct color for selection
                printCentered(">>---> " + optionText , 8 + i);
            }
            else {
                setConsoleColor(0, 255, 0); // Default color
                printCentered(optionText, 8 + i);
            }
        }

        // Handle user input for navigation
        if (isCursorKeyPressed(key)) {
            if (key == 3) { // Up Arrow
                m = (m - 1 + menuOptions - 1) % menuOptions + 1; // Wrap around to last option
            }
            else if (key == 4) { // Down Arrow
                m = (m) % menuOptions + 1; // Wrap back to the first option
            }
        }

        // Check for Enter key to select
        if (GetAsyncKeyState(VK_RETURN) & 0x8000) {
            setConsoleColor(255, 255, 255); // Reset color before exiting
            system("CLS");
            return m; // Return selected option
        }

        Sleep(100); // Add a small delay to avoid input spamming
    }
}


void resetGame(int score) {
    snakeLength = 1;
    snakeBody[0][0] = 0;
    snakeBody[0][1] = 0;
    for (int i = 1; i < MAX_SIZE; i++) {
        snakeBody[i][0] = -1; // Reset body positions (not visible)
        snakeBody[i][1] = -1;
    }


    foodX = -1;
    foodY = -1;


    score = 0;
}

int Menu2() {
    int type = 1; // Default selection
    const int menuOptions = 2; // Total menu options
    int key; // Variable to store key input

    while (true) {
        system("CLS");

        // Display the menu
        setConsoleColor(255, 255, 0);
        cout << "\n\n\n\n\n                                ======================================================";


        printCentered("SELECT style", 6);

        cout << "\n                              =========================================================\n";
        setConsoleColor(255, 255, 255);
        for (int i = 1; i <= menuOptions; i++) {
            string optionText;
            if (i == 1) optionText = "1 = Level Select";
            else if (i == 2) optionText = "2 = Immortal Reign ";

            if (i == type) {
                setConsoleColor(0, 255, 255); // Highlight selected option (bright cyan)
                cout << "  > " << optionText << " <\n";
            }
            else {
                setConsoleColor(255, 255, 255); // Default console color
                cout << "    " << optionText << "\n";
            }
        }

        // Handle user input for navigation
        if (GetAsyncKeyState(VK_UP) & 0x8000) { // Up Arrow Key
            type = (type - 1 + menuOptions - 1) % menuOptions + 1; // Wrap-around
            Sleep(150); // Small delay to prevent rapid input
        }
        else if (GetAsyncKeyState(VK_DOWN) & 0x8000) { // Down Arrow Key
            type = (type) % menuOptions + 1; // Wrap-around
            Sleep(150); // Small delay
        }

        // Confirm selection with Enter key
        if (GetAsyncKeyState(VK_RETURN) & 0x8000) {
            setConsoleColor(255, 255, 255); // Reset console color before exiting
            system("CLS");
            return type; // Return the selected option
        }
        Sleep(30);
    }
}

const int MAX_HIGH_SCORES = 5; // Number of top high scores to maintain
struct HighScore {
    string playerName;
    int score;
};

// Arrays to store high scores for each mode
HighScore infiniteScores[MAX_HIGH_SCORES];
HighScore levelScores[MAX_HIGH_SCORES];
HighScore customScores[MAX_HIGH_SCORES];

// File names for storing high scores
const string INFINITE_FILE = "infinite_high_scores.txt";
const string LEVEL_FILE = "level_high_scores.txt";
const string CUSTOM_FILE = "custom_high_scores.txt";



// Function to load high scores from a file
void displayHighScores() {
    system("CLS");
    gotoxy(10, 2);
    cout << "Max RIZZZ\n";

    gotoxy(10, 4);
    cout << "Creative style:\n";
    for (int i = 0; i < MAX_HIGH_SCORES; i++) {
        gotoxy(12, 17 + i);
        if (!customScores[i].playerName.empty()) {
            cout << i + 1 << ". " << customScores[i].playerName << " - " << customScores[i].score;
        }
        else {
            cout << i + 1 << ". ---";
        }
    }

    gotoxy(10, 10);
    cout << "Marathon style: \n";
    for (int i = 0; i < MAX_HIGH_SCORES; i++) {
       
        gotoxy(12, 5 + i);
        if (!infiniteScores[i].playerName.empty()) {
            cout << i + 1 << ". " << infiniteScores[i].playerName << " - " << infiniteScores[i].score;
        }
        else {
            cout << i + 1 << ". ---";
        }
    }

    gotoxy(10, 16);
    cout << "GLOW UP style: \n";
    for (int i = 0; i < MAX_HIGH_SCORES; i++) {
       
        gotoxy(12, 11 + i);
        if (!levelScores[i].playerName.empty()) {
            cout << i + 1 << ". " << levelScores[i].playerName << " - " << levelScores[i].score;
        }
        else {
            cout << i + 1 << ". ---";
        }
    }

    gotoxy(10, 23);
    cout << " return to the main menu";
    cin.ignore();
    cin.get();
    Sleep(500);

}

void loadHighScores(const string& fileName, HighScore scores[]) {
    ifstream file(fileName);
    if (!file.is_open()) return;

    for (int i = 0; i < MAX_HIGH_SCORES && file; ++i) {
        getline(file, scores[i].playerName);
        file >> scores[i].score;
        file.ignore(); // Ignore the newline character
    }
    file.close();
}

// Function to save high scores to a file
void saveHighScores(const string& fileName, HighScore scores[]) {
    ofstream file(fileName);
    if (!file.is_open()) return;

    for (int i = 0; i < MAX_HIGH_SCORES; ++i) {
        if (!scores[i].playerName.empty()) {
            file << scores[i].playerName << endl;
            file << scores[i].score << endl;
        }
    }
    file.close();
}

// Function to update high scores array
void updateHighScores(HighScore scores[], const string& playerName, int score) {
    for (int i = 0; i < MAX_HIGH_SCORES; ++i) {
        if (score > scores[i].score) {
            // Shift lower scores down
            for (int j = MAX_HIGH_SCORES - 1; j > i; --j) {
                scores[j] = scores[j - 1];
            }
            // Insert the new high score
            scores[i] = { playerName, score };
            break;
        }
    }
}
void displayMenu(int startX, int startY, int selectedIndex) {
    for (int i = 0; i < 7; ++i) {
        gotoxy(startX, startY + i);
        if (i == selectedIndex) {
            // Highlight the selected option
            cout << "-> " << colorNames[i] << endl;
        }
        else {
            cout << "   " << colorNames[i] << endl;
        }
    }
}
int main() {
    // Load high scores from files
    loadHighScores(INFINITE_FILE, infiniteScores);
    loadHighScores(LEVEL_FILE, levelScores);
    loadHighScores(CUSTOM_FILE, customScores);


    int mode = 0;
    int speed;
    srand(time(0));
    int score = 0;



    while (true) {

        mode = mainMenu();

        if (mode == 5) { // Exit the game
            system("CLS");
            cout << "See yaaa";
            break;
        }
        else if (mode == 4) { // Display high scores

            displayHighScores();
            continue;


        }

        resetGame(score);
        system("CLS");

        string playerName;
        cout << "Pick Your Alias: ";
        cin >> playerName;
        Sleep(100);




        int selectedIndex = 0; // Start with the first color
        int key;
        bool running = true;


        int startX = 10, startY = 5;


        // Display instructions
        gotoxy(startX, startY - 2);
        cout << "Hint == UP/DOWN  to navigate and just enter then to select.\n";

        // Display initial menu
        displayMenu(startX, startY, selectedIndex);

        while (true) {
            char key = _getch(); // Get user input

            // Handle arrow key inputs
            if (key == -32) { // Special keys like arrows start with -32
                key = _getch();
                if (key == 72) { // Up arrow
                    selectedIndex = (selectedIndex - 1 + 7) % 7; // Wrap around
                }
                else if (key == 80) { // Down arrow
                    selectedIndex = (selectedIndex + 1) % 7; // Wrap around
                }
            }
            else if (key == '\r') { // Enter key
                break;
            }

            // Clear the menu and redisplay
            system("CLS");
            gotoxy(startX, startY - 2);
            cout << "Hint == UP/DOWN  to navigate and just enter then to select\n";
            displayMenu(startX, startY, selectedIndex);
        }

        // Selection finalized
        system("CLS");
        int selectedColorIndex = selectedIndex;
        cout << "Choosed : " << colorNames[selectedColorIndex] << endl;

        // Assign RGB values
        int X = R[selectedColorIndex];
        int Y = G[selectedColorIndex];
        int Z = B[selectedColorIndex];










        // Game logic per mode
        if (mode == 1) { // Infinite mode
            int x = 400, y = 300, direction = 0, score = 0, speed = 10;
            snakeBody[0][0] = x;
            snakeBody[0][1] = y;
            snakeLength = 1;

            while (true) {
                int x = 400, y = 300;
                int W = 0, w;


                snakeBody[0][0] = x;
                snakeBody[0][1] = y;



                while (true) {
                    myRect1(0, 0, 650, 500, 169, 169, 169);
                    if (foodX == -1 && foodY == -1) {
                        spawnFoodI();
                    }

                    myEllipse(foodX + 2, foodY + 2, foodX + 10, foodY + 10, 255, 255, 0);

                    if (isCursorKeyPressed(w)) {
                        W = w;
                    }

                    updateSnakeInfinite(x, y, W);
                    cout << "Marathon |" << "Aura: " << score << "    \r";
                    if (checkFoodCollisionI(x, y)) {
                        //audio here
                        score += 1;
                        snakeLength += 3;

                        spawnFoodI();
                    }

                    renderSnakeI(R[selectedIndex], G[selectedIndex], B[selectedIndex]);

                    if (checkSelfCollisionI()) {

                        system("CLS");


                        break;
                    }

                    Sleep(10);
                    system("CLS");
                }

                break;

            }
            gameOver(score);
            updateHighScores(infiniteScores, playerName, score);
            saveHighScores(INFINITE_FILE, infiniteScores);
        }
        else if (mode == 2) { // Level mode
            int type;
            type = Menu2();
            Sleep(30);
            // Display the selected option
            cout << "You selected option " << type << "!\n";

            if (type == 1) {
                int level = 1; // Default selection
                const int menuOptions = 3; // Total number of levels



                while (true) {
                    system("CLS"); // Clear the screen

                    // Display the menu
                    setConsoleColor(255, 255, 0); // Yellow for the title
                    cout << "\n\n\n\n\n                              \n";
                    cout << "                                    Decide Your Fate\n";
                    cout << "                              \n";
                    setConsoleColor(255, 255, 255); // Reset to white for options

                    for (int i = 1; i <= menuOptions; i++) {
                        string optionText = "Level " + to_string(i);

                        // Highlight the selected level
                        if (i == level) {
                            setConsoleColor(0, 255,0 ); // Bright cyan for the selected option
                            cout << "                                  > " << optionText << " <\n";
                        }
                        else {
                            setConsoleColor(255,0 , 0); // Default white color
                            cout << "                                    " << optionText << "\n";
                        }
                    }

                    // Handle user input for navigation
                    if (GetAsyncKeyState(VK_UP) & 0x8000) { // Up Arrow Key
                        level = (level - 2 + menuOptions) % menuOptions + 1; // Wrap-around logic
                        Sleep(150); // Delay to prevent rapid input
                    }
                    if (GetAsyncKeyState(VK_DOWN) & 0x8000) { // Down Arrow Key
                        level = (level) % menuOptions + 1; // Wrap-around logic
                        Sleep(150); // Delay to prevent rapid input
                    }

                    // Confirm selection with Enter key
                    if (GetAsyncKeyState(VK_RETURN) & 0x8000) { // Enter key
                        setConsoleColor(255, 255, 255); // Reset console color before exiting

                        // Wait for the Enter key to be released
                        while (GetAsyncKeyState(VK_RETURN) & 0x8000) {
                            Sleep(30); // Small delay to prevent CPU overuse
                        }

                        system("CLS");
                        cout << "Aura " << level << "Confirmed  ,enter to  Proceed" << endl;

                        // Wait for the user to press Enter again
                        cin.ignore();
                        cin.get();
                        break;
                    }

                    Sleep(30); // Short delay for smoother input handling
                }

                int x = 475, y = 237, W = 0; // Initialize game variables
                score = 0;
                snakeLength = 1;
                snakeBody[0][0] = x;
                snakeBody[0][1] = y;
                foodX = -1;
                foodY = -1;

                system("CLS");

                while (true) {
                    drawLevel(level, R[selectedIndex], G[selectedIndex], B[selectedIndex]);

                    if (foodX == -1 && foodY == -1) {
                        spawnFood();
                    }

                    myEllipse(foodX + 2, foodY + 2, foodX + 10, foodY + 10, 255, 255, 0);

                    if (isCursorKeyPressed(W)) {
                        // Direction updated via isCursorKeyPressed
                    }

                    updateSnake(x, y, W);

                    if (checkFoodCollision(x, y)) {
                        //audio here
                        score++;
                        snakeLength++;
                        spawnFood();
                    }

                    renderSnake(R[selectedIndex], G[selectedIndex], B[selectedIndex]);

                    gotoxy(1, 1);
                    cout << "Glow UP: " << level << " | Aura: " << score;

                    if ((level == 1 && checkCollision(x, y)) ||
                        (level == 2 && checkCollision2(x, y)) ||
                        (level == 3 && checkCollision3(x, y)) ||
                        checkSelfCollision()) {
                        cout << "\n Big L , Skill Issue !\n";
                        break;
                    }

                    Sleep(100); // Control game speed
                }
                gameOver(score);
            }

            else if (type == 2) {
                system("CLS");
                int x = 475, y = 237, w = 0, W = 0;
                score = 0;
                int level = 1;
                const int maxWalls = 50;
                int walls = 2;
                int x1[maxWalls], x2[maxWalls], y1[maxWalls], y2[maxWalls];
                int speed = 5;
                clock_t levelStartTime = clock();

                snakeBody[0][0] = x;
                snakeBody[0][1] = y;

                // Initialize walls
                for (int i = 0; i < walls; i++) {
                    x1[i] = 310 + rand() / 2 % 340;
                    y1[i] = 130 + rand() / 2 % 230;
                    if (rand() % 2) {
                        x2[i] = x1[i];
                        y2[i] = 130 + rand() / 2 % 230;
                    }
                    else {
                        y2[i] = y1[i];
                        x2[i] = 310 + rand() / 2 % 340;
                    }
                }


                bool gameRunning = true;
                while (gameRunning) {
                    myRect1(300, 120, 650, 360, R[selectedIndex], G[selectedIndex], B[selectedIndex]);
                    for (int i = 0; i < walls; i++) {
                        myLine3(x1[i], y1[i], x2[i], y2[i], 134, 145, 134);
                    }

                    if (foodX == -1 && foodY == -1) {
                        spawnFood4(x1, y1, x2, y2, walls);
                    }
                    myEllipse(foodX + 2, foodY + 2, foodX + 10, foodY + 10, 255, 255, 0);

                    if (isCursorKeyPressed(w)) {
                        W = w;
                    }

                    updateSnakeC(x, y, W, speed);

                    if (checkFoodCollision(x, y)) {
                        //audio here
                        score++;
                        snakeLength++;
                        gotoxy(1, 1);
                        cout << " Gain 5 score to GLow UP!";
                        gotoxy(1, 2);
                        cout << "Infinite Survival | GLOW UP: " << level << " | Aura: " << score << "\b";

                        spawnFood4(x1, y1, x2, y2, walls);
                    }

                    renderSnake(R[selectedIndex], G[selectedIndex], B[selectedIndex]);

                    // Check for wall collisions
                    for (int i = 0; i < walls; i++) {
                        if (checkCollision4(x, y, x1, y1, x2, y2, walls, i)) {
                            cout << "\nCollision detected! Game Over!" << " Final score: " << score << endl;
                            gameRunning = false; // End the game
                            break;
                        }
                    }

                    // Check for self-collision
                    if (gameRunning && checkSelfCollision()) {
                        cout << "\nBruh,  You Had One Job! You Killed Yourself! RIP!" << " Final Aura: " << score << endl;
                        gameRunning = false; // End the game
                    }

                    // Level progression based on score or time
                    if (gameRunning && (score >= 5 * level)) {
                        level++;
                        score += 2;
                        walls += 1;
                        speed += 1;
                        foodX = -1;
                        foodY = -1;
                        gotoxy(2, 2);
                        cout << "Glow  up! : " << level << " | Aura : " << score << endl;

                        // Generate new walls for the next level
                        for (int i = walls - 2; i < walls; i++) {
                            x1[i] = 300 + rand() % 350;
                            y1[i] = 120 + rand() % 240;
                            if (rand() % 2) {
                                x2[i] = x1[i];
                                y2[i] = 120 + rand() % 240;
                            }
                            else {
                                y2[i] = y1[i];
                                x2[i] = 300 + rand() % 350;
                            }
                        }

                        // Display the new level layout
                        system("CLS");
                        cout << "Level " << level << " - Preview" << endl;
                        myRect1(300, 120, 650, 360, R[selectedIndex], G[selectedIndex], B[selectedIndex]);

                        for (int i = 0; i < walls; i++) {
                            myLine3(x1[i], y1[i], x2[i], y2[i], 134, 145, 134);
                        }

                        cout << "HInt == Press an arrow key to start your aura stage " << level << "...";

                        // Wait for user input to start the level
                        W = 0;
                        while (true) {
                            if (isCursorKeyPressed(w)) {
                                W = w;
                                break;
                            }
                        }

                        // Reset the level start time and clear the screen
                        levelStartTime = clock();
                        system("CLS");
                    }
                    Sleep(100);
                }
            }
            gameOver(score);
            updateHighScores(levelScores, playerName, score);
            saveHighScores(LEVEL_FILE, levelScores);
        }
        else if (mode == 3) { // Custom mode

            system("CLS");

            int x = 400, y = 300;
            int W = 0, w;
            score = 0;

            snakeBody[0][0] = x;
            snakeBody[0][1] = y;

            int Flag = 1; // Game loop flag
            int Walls;
            int x1[100], x2[100], y1[100], y2[100];

            // Wall customization
            cout << "How Many Walls You Wanna Flex?:\n";

            // Loop to get valid input for Walls
            do {
                cin >> Walls;

                if (cin.fail() || Walls <= 0) { // Check for invalid input or negative numbers
                    cin.clear(); // Clear the error state
                    cin.ignore(10000, '\n'); // Arbitrary large number for input buffer clearing

                    cout << "Reminds me of the poem,... Try again.\n";
                }
                else {
                    break; // Exit the loop when valid input is provided
                }
            } while (true);

            cout << "You entered " << Walls << " walls.\n";


            cout << "Yo, walls gotta be in the zone: x (300-650), y (120-360).\n"
                << "And don’t forget: one axis gotta stay locked, fam.\n";

            for (int i = 0; i < Walls; i++) {
                do {
                    system("CLS");
                    myRect1(300 + 50, 120 + 50, 650 + 50, 360 + 50, R[selectedIndex], G[selectedIndex], B[selectedIndex]);

                    for (int j = 0; j < i; j++) {
                        myLine3(x1[j] + 50, y1[j] + 50, x2[j] + 50, y2[j] + 50, 134, 145, 134);
                    }

                 
                  
                    cout << "Yo, where’s wall " << i + 1 << " going down?\n";
                    cout << "Drop the start coords (x1, y1) like you mean it: ";
                    cin >> x1[i] >> y1[i];
                    cout << "Now hit me with the end coords (x2, y2), let’s go!";
                    cin >> x2[i] >> y2[i];
                    if ((x1[i] < 300 || x1[i] > 650) || (y1[i] < 120 || y1[i] > 360) ||
                        (x2[i] < 300 || x2[i] > 650) || (y2[i] < 120 || y2[i] > 360) ||
                        (x1[i] != x2[i] && y1[i] != y2[i])) {
                        cout << "Big Rip, Invalid. Retry, Fam\n";
                    }
                    else {
                        break; // Valid input
                    }
                } while (true);

                system("CLS");
            }

            // Snake speed customization
            do {
                cout << "How fast you wanna go? (5 = chill, 10 = speed demon, 15 = turbo, or let’s break the sound barrier): ";
                cin >> speed;
                if (speed <= 0) cout << "Ayo, speed can’t be zero or negative ;ike ur thinking. Try again fam!\n";
                system("CLS");
            } while (speed <= 0);


            while (Flag) {
                myRect1(300, 120, 650, 360, R[selectedIndex], G[selectedIndex], B[selectedIndex]);

                for (int i = 0; i < Walls; i++) {
                    myLine3(x1[i], y1[i], x2[i], y2[i], 134, 145, 134);
                }

                if (foodX == -1 && foodY == -1) {
                    spawnFood4(x1, y2, x2, y1, Walls);
                }
                myEllipse(foodX, foodY, foodX + 10, foodY + 10, 255, 255, 0);

                if (isCursorKeyPressed(w)) {
                    W = w;
                }

                updateSnakeC(x, y, W, speed);

                if (checkFoodCollision(x, y)) {

                    //audio here
                    score++;
                    cout << "\rCreative  | Aura : " << score << "   ";
                    snakeLength++;
                    spawnFood4(x1, y2, x2, y1, Walls);
                }

                renderSnake(R[selectedIndex], G[selectedIndex], B[selectedIndex]);

                // Check wall collisions
                for (int i = 0; i < Walls; i++) {
                    if (checkCollision4(x, y, x1, y1, x2, y2, Walls, i)) {
                        cout << "\nSnake Murdered Itself! LMAO!\nFinal Aura : " << score << endl;
                        Flag = 0;
                        break;
                    }
                }

                // Check self-collision
                if (checkSelfCollision()) {
                    cout << "\nSelf-collision! Game Over!\nFinal score: " << score << endl;
                    Flag = 0;
                    break;
                }

                Sleep(70);
            }
            gameOver(score);
            // Save the high score
            updateHighScores(customScores, playerName, score);
            saveHighScores(CUSTOM_FILE, customScores);
        }




    }


    return 0;
}