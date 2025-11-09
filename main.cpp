#include <iostream>
#include <raylib.h>
#include <deque>
using namespace std;
int cellSize= 25;
int cellCount= 25;
int offset = 75;
double lastUpdateTime = 0;
bool ElementIndeque(deque<Vector2> collection,Vector2 elem){
    for(int i=0;i<(int)collection.size();i++)
        if(collection[i].x == elem.x && collection[i].y == elem.y)
            return true;
    return false;
}
bool eventTriggered(double interval){
    double currentTime=GetTime();
    if (currentTime-lastUpdateTime >= interval)
        {
            lastUpdateTime=currentTime;
            return true;
        }
    return false;
}
class Snake{
    public:
        deque<Vector2> body = {Vector2{6,9},Vector2{5,9},Vector2{4,9}};
        Vector2 direction = {1,0};
        bool addSegment = false;

    void Draw(){  
        for(int i=0;i<int(body.size());i++){
            float x=body[i].x;
            float y = body[i].y;
            Rectangle segment= Rectangle{offset+x*cellSize,offset+y*cellSize,(float)cellSize,(float)cellSize};
            DrawRectangleRounded(segment,0.5,5,BLACK);
        }
    }
    
    void Update(){
        body.push_front({body[0].x+direction.x,body[0].y+direction.y});
        if(addSegment==true){
            addSegment=false;
        }else{
        body.pop_back();
        }
    }
    void Reset(){
        body= deque<Vector2> {Vector2{6,9},Vector2{5,9},Vector2{4,9}};
        direction={1,0};
    }
};

class Food{
    public:
    Vector2 position;
    Food(deque<Vector2> snakeBody){
        position=GenerateRandomPos(snakeBody);
    }
    void Draw(){
        DrawRectangle(offset+position.x*cellSize,offset+position.y*cellSize,cellSize,cellSize,BLACK);
    }
    Vector2 GenerateRandomCell(){
        float x= GetRandomValue(0,cellCount-1);
        float y = GetRandomValue(0, cellCount-1);
        return Vector2{x,y};
    }
    Vector2 GenerateRandomPos(deque<Vector2> snakeBody){
      
        Vector2 pos=GenerateRandomCell();
        while(ElementIndeque(snakeBody,pos))
        {
            pos=GenerateRandomCell();
        }
        return pos;
    }
};

class Game{
    public:
       Snake snake = Snake();
       Food food = Food(snake.body);
       bool running = true;
       int score=0;
    void Draw(){
        food.Draw();
        snake.Draw();}
    void Update(){
        if (running){
        snake.Update();
        CheckCollFood();
        CheckCollWithEdge();
        CheckCollWithBody();
        }
    }
    void CheckCollFood(){
        if (snake.body[0].x==food.position.x && snake.body[0].y == food.position.y)
        {
            food.position=food.GenerateRandomPos(snake.body);
            score++;
            snake.addSegment=true;
        }
    }
    void CheckCollWithEdge(){
        if(snake.body[0].x==cellCount || snake.body[0].x==-1)
        {
            GameOver();
        }
        if(snake.body[0].y==cellCount || snake.body[0].y==-1)
        {
            GameOver();
        }
    }
    void CheckCollWithBody(){
        deque<Vector2> headlessBody = snake.body;
        headlessBody.pop_front();
        if(ElementIndeque(headlessBody,snake.body[0]))
            GameOver();
    }
    void GameOver(){
       snake.Reset();
       food.position= food.GenerateRandomPos(snake.body);
       score=0;
       running = false;
    }
};
int main () {
    cout<< "Starting game..."<<"\n";
    InitWindow(2*offset+cellSize*cellCount,2*offset + cellCount*cellCount, "Retro Snake");
    //game loop part of the program 60fps
    Game game=Game();
    SetTargetFPS(60);
    while (WindowShouldClose() ==false)
    {
        BeginDrawing();
        if(eventTriggered(0.2))
            game.Update();
        if(IsKeyPressed(KEY_UP) && game.snake.direction.y!=1)
            {
                game.snake.direction={0,-1};
                game.running=true;
            }
        else if(IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1)
            {
                game.snake.direction={0,1};
                game.running=true;
            }
        else if(IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1)
            {
                game.snake.direction={-1,0};
                game.running=true;
            }
        else if(IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1)
            {
                game.snake.direction={1,0};
                game.running=true;
            }
        ClearBackground(DARKGREEN);
        DrawRectangleLinesEx(Rectangle{(float)offset-5,(float)offset-5,(float)cellCount*cellSize+10,(float)cellCount*cellSize+10},5,BLACK);
        DrawText(TextFormat("%i",game.score), offset-5,offset+cellSize*cellCount+5,40,BLACK);
        game.Draw();

        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}