#include "raylib.h"
#include <iostream>
#include <cstdlib>
#include <vector>
#include <string>
#include <fstream>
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
    int CurScore;

    int badAppleCX = (rand()%36 + 2)*25, badAppleCY = (rand()%28 + 2)*25;

    vector <Vector2> history;
    Vector2 velocity = {0,0};
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake Xenzia");
    SetTargetFPS(10);

    int OldKey = 0;

    bool flag = true;

    int step = 1;
    bool boosted = false;

    enum play {Off,On};
    play CurrentScreen = Off;

    while (!WindowShouldClose()) {

        while(CurrentScreen == Off && !WindowShouldClose()){  //Homepage
            BeginDrawing();
                ClearBackground(GREEN);
                DrawText("SNAKE",150,100,200,WHITE);
                DrawText("XENZIA",110,280,200,WHITE);
                DrawText("Press Space to Play",260,600,40,WHITE);
            EndDrawing();
            if(IsKeyPressed(KEY_SPACE)) CurrentScreen = On;
        }

        while (!WindowShouldClose() && flag) {

            if(IsKeyPressed(KEY_RIGHT) && OldKey != KEY_RIGHT && OldKey != KEY_LEFT){  //Movement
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
                
            bool eaten = false;                                         //Good Apple spawn
            Vector2 appleCenter = {float(AppleCX),float(AppleCY)};
            Rectangle headRect = {snake_pos.x,snake_pos.y,50,50};
            if (CheckCollisionCircleRec(appleCenter, 10, headRect)) {
                count++;
                AppleCX = (rand()%36 + 2)*25;
                if(AppleCX % 50 == 0) AppleCX+=25;
                AppleCY = ((rand()%28 + 2)*25);
                if(AppleCY % 50 == 0) AppleCY+=25;
                eaten = true;
            }

            Vector2 badAppleCenter = {float(badAppleCX),float(badAppleCY)};     //bad apple spawn
            if(eaten){
                badAppleCX = (rand()%36 + 2)*25;
                if(badAppleCX % 50 == 0) badAppleCX+=25;
                badAppleCY = ((rand()%28 + 2)*25);
                if(badAppleCY % 50 == 0) badAppleCY+=25;
                while(AppleCX == badAppleCX && AppleCY == badAppleCY){
                    badAppleCX = (rand()%36 + 2)*25;
                    if(badAppleCX % 50 == 0) badAppleCX+=25;
                    badAppleCY = ((rand()%28 + 2)*25);
                    if(badAppleCY % 50 == 0) badAppleCY+=25;
                }
            }


            if (CheckCollisionCircleRec(badAppleCenter, 10, headRect) && CurScore >= 100) { 
                flag = false;
            }
        
            if((snake_pos.x < 8 || snake_pos.x>940) || (snake_pos.y < 8 || snake_pos.y > 740)){  //Collision with walls
                flag = false;
                break;
            }

            for (int i = 1; i <= count; i++){              //Self-collision
                if (i < (int)history.size()){
                    Rectangle bodySegmentRect = {history[i].x,history[i].y,50,50};
                    if (CheckCollisionRecs(headRect, bodySegmentRect)) {
                        flag = false; 
                        break;        
                    }
                }
            }

            if(!flag) break;

            CurScore = count*10;    
            string ScoreDisplay= to_string(CurScore);

            BeginDrawing();                                             //Score display
                ClearBackground(GREEN);
                DrawText(ScoreDisplay.c_str(),880,70,40,BLACK);

                DrawRectangle(snake_x, snake_y,50,50, WHITE);
                
                history.insert(history.begin(), snake_pos);      //Old rectangles
                if (history.size() > 2000) history.pop_back();
                for (int i = 1; i <= count; i++) {                    
                    if (i < (int)history.size()) {
                        DrawRectangle(int(history[i].x), int(history[i].y), 50, 50, DARKGREEN);
                    }
                }        

                DrawCircle(AppleCX, AppleCY, 10, RED);      
                if(CurScore >=100){                                     //Bad Apple display
                    DrawCircle(badAppleCX, badAppleCY, 10, DARKPURPLE);
                }


                for(int i=0;i<SCREEN_HEIGHT/50;i++){       //Background grid
                    DrawLine(0,i*50,SCREEN_WIDTH,i*50,WHITE);
                }
                for(int i=0;i<SCREEN_WIDTH/50;i++){
                    DrawLine(i*50,0,i*50,SCREEN_HEIGHT,WHITE);
                }

                DrawRectangle(0, 0, SCREEN_WIDTH, 50, DARKGREEN);               //Walls     
                DrawRectangle(0, SCREEN_HEIGHT-50, SCREEN_WIDTH, 50, DARKGREEN);   
                DrawRectangle(0, 0, 50, SCREEN_HEIGHT, DARKGREEN);                       
                DrawRectangle(SCREEN_WIDTH - 50, 0, 50, SCREEN_HEIGHT,DARKGREEN); 
                          
            EndDrawing();
        }

        if(!flag && !WindowShouldClose()){
            WaitTime(0.5);
            BeginDrawing();
                ClearBackground(GREEN);
                DrawText("YOU",200,130,280,WHITE);
                DrawText("DIED!",100,400,280,WHITE);
            EndDrawing();
            WaitTime(2);

            ifstream odata("Scores.txt");      //Score saving
            int numHighScore;
            odata >> numHighScore;
            
            string strCurrentScore = to_string(CurScore);
            string strHighScore = to_string(numHighScore);

            int NewHighScore;
            if(numHighScore < CurScore) NewHighScore = CurScore;
            
            if(CurScore <= numHighScore){
                ofstream idata("Scores.txt");
                idata << numHighScore;
            } else {
                ofstream idata("Scores.txt");
                idata << CurScore;
            }

            string strNewHighScore = to_string(NewHighScore);

            Rectangle playAgainBtn = {350, 700, 320, 70};
            while (!WindowShouldClose()) {
                Vector2 mousePos = GetMousePosition();
                bool isHovered = CheckCollisionPointRec(mousePos, playAgainBtn);

                if (isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    snake_pos = {100.0, 100.0};
                    snake_x = 0;
                    snake_y = 0;
                    AppleCX = 325;
                    AppleCY = 325;
                    count = 0;
                    CurScore = 0;
                    badAppleCX = (rand()%36 + 2)*25;
                    badAppleCY = (rand()%28 + 2)*25;
                    history.clear();
                    velocity = {0, 0};
                    OldKey = 0;
                    flag = true;
                    CurrentScreen = On;
                    break;
                }

                BeginDrawing();                                 //Score Page
                    ClearBackground(GREEN);    
                    DrawText("GAME OVER!",70,100,130,WHITE);             
                    DrawText("New Score",40,350,70,BLACK);
                    DrawText(strCurrentScore.c_str(),200,450,60,WHITE);
                    DrawText("High Score",540,350,70,BLACK);
                    DrawText(strHighScore.c_str(),680,450,60,WHITE);

                    if(CurScore > numHighScore){
                        DrawText("Woohoo!",370,550,50,WHITE);
                        DrawText("New High Score",270,600,50,WHITE);
                    }

                    DrawRectangleRec(playAgainBtn, BLACK);
                    DrawRectangleLinesEx(playAgainBtn, 3, WHITE);
                    DrawText("Play Again", 385, 710, 40, WHITE);
                EndDrawing();
            }
        }
    }
    
    CloseWindow();
    return 0;
}