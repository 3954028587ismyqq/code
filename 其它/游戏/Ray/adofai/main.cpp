#include <raylib.h>
#include <raygui.h>
#include <algorithm>
#include <iostream>
#include <charconv>
#include <cstring>
#include <thread>
#include <chrono>
#include <cmath>
using namespace std;


double angle = 0.0;
double radius = 50.0;
double cx = 0.0, cy = 0.0;
double angularSpeed = 0.05;
struct point {
	double x;
	double y;
	Color col;
};
inline void run(const point& a, point& b) {
	b.x = a.x + radius * cos(angle);
	b.y = a.y + radius * sin(angle);
	angle += angularSpeed;
	if (angle > 2 * M_PI) angle -= 2 * M_PI;
}
int main() {
	point a, b;
	a = {100, 100, {0, 255, 0, 255}};
	b = {110, 100, {255, 0, 0, 255}};
	SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_TOPMOST | FLAG_VSYNC_HINT);
	InitWindow(800, 600, "");
	SetTargetFPS(120);
	MaximizeWindow();
	Image img = GenImageColor(1920, 16804, WHITE);
	while (!WindowShouldClose()) {
		if (GetKeyPressed() != 0) {
			swap(a, b);
			angle = atan2(b.y - a.y, b.x - a.x);
		}
		ImageClearBackground(&img, WHITE);
		run(a, b);
		ImageDrawCircle(&img, a.x, a.y, 10, a.col);
		ImageDrawCircle(&img, b.x, b.y, 10, b.col);
		Texture texture = LoadTextureFromImage(img);
		BeginDrawing();
		ClearBackground(WHITE);
		DrawTexture(texture, 0, 0, WHITE);
		EndDrawing();
		UnloadTexture(texture);
	}
	CloseWindow();
	return 0;
}
