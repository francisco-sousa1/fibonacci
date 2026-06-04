#include <stdio.h>
#include "raylib.h"

#define WIDTH 900
#define HEIGHT 600
#define COUNT 8
#define SCALE 10

int numbers[COUNT];

enum Flip {
    RIGHT, UP, LEFT, DOWN
};

void init_numbers() {
    numbers[0] = 1;
    numbers[1] = 1;
    for(int i = 2; i < COUNT; i++) {
        numbers[i] = numbers[i-1] + numbers[i-2];
    }
}

void print_numbers() {
    for(int i = 0; i < COUNT; i++) {
        printf("numbers[%d]=%d\n", i, numbers[i]);
    }
}

void draw_fibonacci() {
    int current_X = 450;
    int current_Y = 300;
    int previous_size = 0;
    enum Flip flip = RIGHT;
    for(int i = 0; i < COUNT; i++) {
        int size = numbers[i] * SCALE;
        DrawRectangle(current_X, current_Y, size, size, BLACK);
        DrawRectangle(current_X+1, current_Y+1, size-2, size-2, MAROON);
        Vector2 center;
        float startAngle;
        float endAngle;
        switch(flip) {
            case RIGHT:
                center = (Vector2){current_X + size, current_Y};
                startAngle = 90;
                endAngle = 180;
                current_X += size;
                current_Y -= previous_size;
                flip = UP;
                break;
            case UP:
                center = (Vector2){current_X, current_Y};
                startAngle = 0;
                endAngle = 90;
                current_X -= previous_size;
                current_Y -= size + previous_size;
                flip = LEFT;
                break;
            case LEFT:
                center = (Vector2){current_X, current_Y + size};
                startAngle = 270;
                endAngle = 360;
                current_X -= size + previous_size;
                flip = DOWN;
                break;
            case DOWN:
                center = (Vector2){current_X + size, current_Y + size};
                startAngle = 180;
                endAngle = 270;
                current_Y += size;
                flip = RIGHT;
                break;
        }
        DrawCircleSectorLines(center, size, startAngle, endAngle, 32, BLACK);
        previous_size = size;
    }
}

int main() {
    InitWindow(WIDTH, HEIGHT, "Fibonacci");
    init_numbers();
    print_numbers();
    while(!WindowShouldClose()) {
        BeginDrawing();
	    ClearBackground(GOLD);

        draw_fibonacci();
        
        EndDrawing();
    }

    return 0;
}
