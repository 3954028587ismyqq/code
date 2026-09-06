#include <algorithm>
#include <iostream>
#include <charconv>
#include <cstring>
#include <thread>
#include <chrono>
#include <cmath>
#define RAYGUI_IMPLEMENTATION
#include <raylib.h>
#include <raygui.h>
using namespace std;


struct rect {
	double x;
	double y;
	double w;
	double h;
	Image* img;
	Color color;
	double Spend;
	double Acceleration;
	void draw() {
		ImageDrawRectangle(img, x, y, w, h, color);
	}
};
int main() {
	InitWindow(200, 200, "");
	SetTargetFPS(60);
	Image img = GenImageColor(200, 200, BLANK);
	rect player{100, 100, 10, 10, &img, BLACK, 5};
	while (!WindowShouldClose()) {
		ImageClearBackground(&img, BLANK);
		player.draw();
		Texture texture = LoadTextureFromImage(img);
		if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
			player.x -= player.Spend;
			player.Acceleration -= player.Spend * player.Spend * 0.1;
		} else {
			player.Acceleration = 0;
		}
		if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
			player.x += player.Spend;
			player.Acceleration += player.Spend * player.Spend * 0.1;
		} else {
			player.Acceleration = 0;
		}
		player.x += player.Acceleration;
		BeginDrawing();
		ClearBackground(WHITE);
		DrawTexture(texture, 0, 0, WHITE);
		EndDrawing();
		UnloadTexture(texture);
	}
	CloseWindow();
	return 0;
}
