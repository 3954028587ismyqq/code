#include <unordered_set>
#include <windows.h>
#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <thread>
#include <atomic>
#include <chrono>
#include <random>
#include <cstdio>
#include <deque>
using namespace std;
using namespace chrono;
const int width = 20;
const int height = 20;


int x, y, score;
pair<int, int> fruit;
unordered_set<int> snakevis;
deque<pair<int, int>> snake; // 存储蛇身体的坐标
enum eDirection {LEFT, RIGHT, UP, DOWN} dir;

random_device rd;
uniform_int_distribution<> dis_x(2, width);
uniform_int_distribution<> dis_y(2, height);

void GameOver(bool flag = 0) {
	if (flag) {
		while (!_kbhit());
	} else {
		printf("\033[2J"); // 清屏
		printf("\033[%d;%dH", height / 2 + 1, width / 2 - 6);
		printf("\033[31mYou are die!!!\n");
		exit(0);
	}
}
void input() {
	if (_kbhit()) {
		switch (_getch()) {
			case 'a':
				if (snake.size() <= 1 || dir != RIGHT) dir = LEFT;
				break;
			case 'd':
				if (snake.size() <= 1 || dir != LEFT) dir = RIGHT;
				break;
			case 'w':
				if (snake.size() <= 1 || dir != DOWN) dir = UP;
				break;
			case 's':
				if (snake.size() <= 1 || dir != UP) dir = DOWN;
				break;
			case 'x':
				GameOver(1);
		}
	}
}
void update() {
	auto[x, y] = snake.front();
	// 移动蛇头
	switch (dir) {
		case UP:
			x--;
			break;
		case LEFT:
			y--;
			break;
		case DOWN:
			x++;
			break;
		case RIGHT:
			y++;
			break;
	}
	snake.push_front({x, y});
	printf("\033[%d;%dHO", x, y);
	// 检查是否吃到水果
	if (snake[0] == fruit) {
		score += 1;
		fruit = {dis_x(rd), dis_y(rd)};
		printf("\033[%d;%dHX", fruit.first, fruit.second);
	} else {
		// 去除尾部
		auto[x, y] = snake.back();
		printf("\033[%d;%dH ", x, y);
		snake.pop_back();
	}
	// 将上一个蛇头变为蛇身
	if (snake.size() >= 2) printf("\033[%d;%dHo", snake[1].first, snake[1].second);

	// 检查碰撞墙壁
	if (snake[0].first >= width || snake[0].first < 0 ||
	    snake[0].second >= height || snake[0].second < 0) {
		GameOver();
	}

	// 检查碰撞自身
	for (size_t i = 1; i < snake.size(); i++) {
		if (snake[0].first == snake[i].first && snake[0].second == snake[i].second) {
			GameOver();
		}
	}
}
void init() {
	printf("\033[7m");
	printf("\033[2J"); // 清屏
	printf("\033[?25l");
	printf("%s\n", string(width + 2, '#').c_str()); // 绘制上边界
	for (int i = 1; i <= height; i++) printf("#%s#\n", string(width, ' ').c_str()); // 绘制左右边界
	printf("%s\n", string(width + 2, '#').c_str()); // 绘制下边界
	printf("\t\t\033[32m得分: 0\033[0m\n"); // 绘制得分
	printf("\033[10;10HO");
	
	fruit = {dis_x(rd), dis_y(rd)};
	printf("\033[%d;%dHX", fruit.first, fruit.second);
}
int main() {
	init();
	snake.push_front({10, 10});
	while (true) {
		input();
		update();
		this_thread::sleep_for(chrono::milliseconds(300));
	}
	return 0;
}
