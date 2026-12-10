#include <iostream>
#include "raylib.h"

int player_score = 0;
int cpu_score = 0;

Color DullBlueViolet = Color{128, 113,158,255};
Color ivoryBuff = Color{235, 211,162,255};
Color mineralGray = Color{162, 176,173,255};
Color VioletRed = Color{100, 45, 94, 255};
Color GrayishLavender = Color{181, 177, 216, 255};

class Ball {
public:
    float x, y;
    int speed_x, speed_y;
    int radius;

    void Draw() {
        DrawCircle(x,y, radius, mineralGray);
    }

    void Update() {
        x += speed_x;
        y += speed_y;

        if ((y + radius >= GetScreenHeight()) || (y - radius <= 0)) {
            speed_y *= -1;
        }
        if (x + radius >= GetScreenWidth()){
            player_score ++;
            ResetBall();
        }
        if (x - radius <= 0){
            cpu_score ++;
            ResetBall();
        }
    }

    void ResetBall() {
        x = GetScreenWidth() / 2;
        y = GetScreenHeight() / 2;

        int speed_choices[2] = {-1, 1};
        speed_x *= speed_choices[GetRandomValue(0,1)];
        speed_y *= speed_choices[GetRandomValue(0,1)];
    }
};

class Paddle {
protected:
    void LimitMovement() {
        if (y <= 0) {
            y = 0;
        }
        if (y + height >= GetScreenHeight()) {
            y = GetScreenHeight() - height;
        }
    }
public:
    float x, y;
    int speed;
    float height, width;

    void Draw() {
        DrawRectangleRounded(Rectangle{x,y,width,height},0.8,0,mineralGray);
        //DrawRectangle(x,y,width,height,mineralGray);
    }

    void Update() {
        if (IsKeyDown(KEY_UP)) {
            y -= speed;
        }
        if (IsKeyDown(KEY_DOWN)) {
            y += speed;
        }
        LimitMovement();
    }

};

class CpuPaddle: public Paddle {
    public:

    void Update(int ball_y) {
        if (y + height/2 >= ball_y) {
            y -= speed;
        }
        if (y + height/2 <= ball_y) {
            y += speed;
        }
        LimitMovement();
    }
};

Ball ball;
Paddle player;
CpuPaddle cpu;

int main() {
    // Initialization
    // -----------------------------------------------------------------------------------------------------------------
    const int SCREEN_WIDTH = 1200;
    const int SCREEN_HEIGHT = 800;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pong - Game");
    std::cout << "Starting the game..." << std::endl;
    SetTargetFPS(60);

    ball.radius = 20;
    ball.x = SCREEN_WIDTH/2;
    ball.y = SCREEN_HEIGHT/2;
    ball.speed_x = 7;
    ball.speed_y = 7;

    player.height = 100;
    player.width = 25;
    player.x = 5;
    player.y = SCREEN_HEIGHT/2 - player.height/2;
    player.speed = 6;

    cpu.height = 100;
    cpu.width = 25;
    cpu.x = SCREEN_WIDTH - 5 - cpu.width;
    cpu.y = SCREEN_HEIGHT/2 - cpu.height/2;
    cpu.speed = 6;


    // Main game loop
    while (!WindowShouldClose()) {
        // Update
        //--------------------------------------------------------------------------------------------------------------
        ball.Update();
        player.Update();
        cpu.Update(ball.y);

        if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{player.x, player.y, player.width, player.height})) {
            ball.speed_x *= -1;
        }
        if (CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius, Rectangle{cpu.x, cpu.y, cpu.width, cpu.height})) {
            ball.speed_x   *= -1;
        }
        // TODO: Update your variables here
        //--------------------------------------------------------------------------------------------------------------
        // Draw
        //--------------------------------------------------------------------------------------------------------------
        BeginDrawing();
            ClearBackground(VioletRed);
            DrawRectangle(0,0,SCREEN_WIDTH/2,SCREEN_HEIGHT,DullBlueViolet);
            //DrawCircle(SCREEN_WIDTH/2, SCREEN_HEIGHT/2, 150, ivoryBuff);
            DrawCircle(SCREEN_WIDTH/2, SCREEN_HEIGHT/2, 150, GrayishLavender);
            //DrawLine(SCREEN_WIDTH/2, 0, SCREEN_WIDTH/2, SCREEN_HEIGHT, ivoryBuff);
            ball.Draw();
            player.Draw();
            cpu.Draw();
            DrawText(TextFormat("%i",player_score),SCREEN_WIDTH/4 - 20, 20, 80, ivoryBuff);
            DrawText(TextFormat("%i", cpu_score), 3*SCREEN_WIDTH/4 - 20, 20, 80, ivoryBuff);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
