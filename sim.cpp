#include <iostream>
#include <raylib.h>
#include <cmath>
#include <deque>
#include <vector>

using namespace std;

//const int width=GetMonitorWidth(GetCurrentMonitor());const int height=GetMonitorHeight(GetCurrentMonitor());
int width;
int height;

const float gravity=0.5f;
const float elasticty=0.75f;
const float friction=0.97f;

void calibrate(int w,int h){
    width=w;
    height=h;
}

float last=0;

bool time(float interval){
    float current=GetTime();
    if(current-last>=interval){
        last=current;
        return 1;
    }
    return 0;
}

class Ball{
    public:
        deque<Vector2> balls={{100,100},{200,300}};
        deque<float> speedx={10.0f,10.0f};
        deque<float> speedy={0.0f,-0.5f};
        float radius=20;

        void Draw(){
            if(balls.empty()==false){
                for(int i=0;i<balls.size();i++){
                    DrawCircle(balls[i].x,balls[i].y,radius,RED);
                }
            }
        }
        void Update(){
            if(balls.empty()==false){
                for(int i=0;i<balls.size();i++){
                    speedy[i]+=gravity;
                    balls[i].x+=speedx[i];
                    balls[i].y+=speedy[i];
                }
            }
            
                
        }
        void Check(){
            if(balls.empty()==false){
                for(int i=balls.size()-1;i>=0;i--){
                    if(balls[i].y+radius>=height){
                        balls[i].y=height-radius;
                        speedy[i]*=-elasticty;
                        speedx[i]*=friction;
                        if(abs(speedy[i])<0.3f){
                            speedy[i]=0;
                        }
                    }
                    if(balls[i].x-radius<=0){
                        balls[i].x=radius;
                        speedx[i]*=-1;
                        speedx[i]*=friction;
                    }
                    if(balls[i].x+radius>=width){
                        balls[i].x=width-radius;
                        speedx[i]*=-1;
                        speedx[i]*=friction;
                    }
                    if(balls[i].y>=height-radius) {
                        if(abs(speedy[i])==0){
                            speedx[i]*=friction;
                            if(abs(speedx[i])<0.1f) speedx[i]=0;
                        }
                    }
                    if(speedx[i]==0&&speedy[i]==0){
                        balls.erase(balls.begin()+i);
                        speedx.erase(speedx.begin()+i);
                        speedy.erase(speedy.begin()+i);
                    }
                }
                
            }
            }
            
        void Add(Vector2 pos, float spy,float spx){
            balls.push_back(pos);
            speedx.push_back(spx);
            speedy.push_back(spy);
        }
};

Ball ball;

int t=1;
bool pause=0;

void spawner(){
    float randomx[15]={1,2,3,4,5,6,9,20,40,2,12,9,1,13,34};
    if(pause==0&&time(0.01)){
        ball.Add(Vector2{t*10.0f,80},0,randomx[GetRandomValue(0,14)]);
        t++;
        if(t>width/10){
            t=0;
            pause=1;
        }
    }
    else if(pause==1){
        if(time(7)){
            pause=0;
        }
    }
}

int main(){
    InitWindow(1,1,"calibrate");

    calibrate(GetMonitorWidth(GetCurrentMonitor()),GetMonitorHeight(GetCurrentMonitor()));
    
    CloseWindow();

    InitWindow(width,height,"simulator for practice");
    SetTargetFPS(60);
    
    //cout<<width<<" "<<height;

    while(!WindowShouldClose()){
        Vector2 pos=GetMousePosition();
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            ball.Add(pos,0,10);
        }

        spawner();

        ball.Check();
        ball.Update();

        BeginDrawing();
        ClearBackground(BLACK);
        ball.Draw();

        EndDrawing();

    }

    CloseWindow();

    return 0;
}
