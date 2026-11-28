#include "raylib.h"
#include <iostream>
#include <cstdlib>
#include <vector>
#include <string>
using namespace std;


int main() {
    const int SCREEN_WIDTH = 1000;
    const int SCREEN_HEIGHT = 800;

    Vector2 snake_pos {100.0,100.0};
    float snake_speed_x = 50, snake_speed_y = 50;
    int snake_x {0}, snake_y {0};

    int AppleCX = 325;
    int AppleCY = 325;
    int count {0};

    vector <Vector2> history;
    Vector2 velocity = {0,0};
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake Xenzia");
    SetTargetFPS(14);

    int OldKey = 0;

    bool flag = true;

    int step = 1;
    bool boosted = false;

    while (!WindowShouldClose()) {

        if(IsKeyPressed(KEY_RIGHT) && OldKey != KEY_RIGHT && OldKey != KEY_LEFT){
            velocity = {float(snake_speed_x),0};

            OldKey = KEY_RIGHT;
        } else if(IsKeyPressed(KEY_LEFT) && OldKey != KEY_LEFT && OldKey != KEY_RIGHT){
            velocity = {-float(snake_speed_x),0};

            OldKey = KEY_LEFT;

        } else if(IsKeyPressed(KEY_DOWN) && OldKey != KEY_DOWN && OldKey != KEY_UP){
            velocity = {0,float(snake_speed_y)};

            OldKey = KEY_DOWN;

        } else if(IsKeyPressed(KEY_UP) && OldKey != KEY_UP && OldKey != KEY_DOWN){
            velocity = {0,-float(snake_speed_y)};

            OldKey = KEY_UP;

        }

        snake_pos.x += velocity.x;
        snake_pos.y += velocity.y;

        snake_x = int(snake_pos.x);
        snake_y = int(snake_pos.y);

        history.insert(history.begin(), snake_pos);
        if (history.size() > 2000) history.pop_back();
            

        Vector2 appleCenter = {float(AppleCX),float(AppleCY)};
        Rectangle headRect = {snake_pos.x,snake_pos.y,50,50};
        if (CheckCollisionCircleRec(appleCenter, 10, headRect)) {
            count++;
            AppleCX = (rand()%36 + 2)*25;
            if(AppleCX % 50 == 0) AppleCX+=25;
            AppleCY = ((rand()%28 + 2)*25);
            if(AppleCY % 50 == 0) AppleCY+=25;
        }

        if((snake_pos.x < 8 || snake_pos.x>940) || (snake_pos.y < 8 || snake_pos.y > 740)){
            flag = false;
            break;
        }

        int score = count*10;

        string ScoreDisplay= to_string(score);

        BeginDrawing();
            ClearBackground(GREEN);
            DrawText(ScoreDisplay.c_str(),920,70,40,BLACK);

            DrawRectangle(snake_x, snake_y,50,50, WHITE);

            
            for (int i = 1; i <= count; i++) {
                int idx = i * step;
                if (idx < (int)history.size()) {
                    DrawRectangle(int(history[idx].x), int(history[idx].y), 50, 50, DARKGREEN);
                }
            }        

            DrawCircle(AppleCX, AppleCY, 10, RED);

            for(int i=0;i<SCREEN_HEIGHT/50;i++){
                DrawLine(0,i*50,SCREEN_WIDTH,i*50,WHITE);
            }
            for(int i=0;i<SCREEN_WIDTH/50;i++){
                DrawLine(i*50,0,i*50,SCREEN_HEIGHT,WHITE);
            }

            DrawRectangle(0, 0, SCREEN_WIDTH, 50, DARKGREEN);                        
            DrawRectangle(0, SCREEN_HEIGHT-50, SCREEN_WIDTH, 50, DARKGREEN);   
            DrawRectangle(0, 0, 50, SCREEN_HEIGHT, DARKGREEN);                       
            DrawRectangle(SCREEN_WIDTH - 50, 0, 50, SCREEN_HEIGHT,DARKGREEN); 
            
            
            
            
        EndDrawing();

        cout << snake_x << " " << snake_y << endl;

    }

    if(!flag){
        WaitTime(0.4);
        BeginDrawing();
            ClearBackground(GREEN);
            DrawText("YOU",200,130,280,WHITE);
            DrawText("DIED!",100,400,280,WHITE);
        EndDrawing();
        WaitTime(1.5);
    }


    

    CloseWindow();
    return 0;
}