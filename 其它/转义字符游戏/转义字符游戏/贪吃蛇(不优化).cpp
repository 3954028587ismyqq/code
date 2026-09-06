#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

bool gameOver;
const int width = 20;
const int height = 20;
int x, y, fruitX, fruitY, score;
vector<pair<int, int>> snake; // 存储蛇身体的坐标
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

void Setup() {
	gameOver = false;
	dir = STOP;
	x = width / 2;
	y = height / 2;
	fruitX = rand() % width;
	fruitY = rand() % height;
	score = 0;
	snake.clear();
	snake.push_back({x, y}); // 初始化蛇头
}

void Draw() {
	system("cls"); // 清屏
	
	// 绘制上边界
	for (int i = 0; i < width + 2; i++)
		cout << "#";
	cout << endl;
	
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			if (j == 0)
				cout << "#"; // 左边界
			
			// 绘制蛇头或身体
			bool isBody = false;
			for (size_t k = 0; k < snake.size(); k++) {
				if (snake[k].first == j && snake[k].second == i) {
					if (k == 0)
						cout << "O"; // 蛇头
					else
						cout << "o"; // 蛇身
					isBody = true;
					break;
				}
			}
			
			// 绘制水果
			if (j == fruitX && i == fruitY && !isBody)
				cout << "F";
			else if (!isBody)
				cout << " ";
			
			if (j == width - 1)
				cout << "#"; // 右边界
		}
		cout << endl;
	}
	
	// 绘制下边界
	for (int i = 0; i < width + 2; i++)
		cout << "#";
	cout << endl;
	
	cout << "得分: " << score << endl;
}

void Input() {
	if (_kbhit()) {
		switch (_getch()) {
		case 'a':
			if (dir != RIGHT) dir = LEFT;
			break;
		case 'd':
			if (dir != LEFT) dir = RIGHT;
			break;
		case 'w':
			if (dir != DOWN) dir = UP;
			break;
		case 's':
			if (dir != UP) dir = DOWN;
			break;
		case 'x':
		case 'X':
			gameOver = true;
			break;
		}
	}
}

void Logic() {
	// 保存旧尾部位置，用于可能的增长
	pair<int, int> prevTail = snake.back();
	
	// 移动蛇身
	for (size_t i = snake.size() - 1; i > 0; i--) {
		snake[i] = snake[i - 1];
	}
	
	// 移动蛇头
	switch (dir) {
	case LEFT:
		snake[0].first--;
		break;
	case RIGHT:
		snake[0].first++;
		break;
	case UP:
		snake[0].second--;
		break;
	case DOWN:
		snake[0].second++;
		break;
	}
	
	// 检查是否吃到水果
	if (snake[0].first == fruitX && snake[0].second == fruitY) {
		score += 10;
		fruitX = rand() % width;
		fruitY = rand() % height;
		// 增加蛇长度
		snake.push_back(prevTail);
	}
	
	// 检查碰撞墙壁
	if (snake[0].first >= width || snake[0].first < 0 ||
		snake[0].second >= height || snake[0].second < 0) {
		gameOver = true;
	}
	
	// 检查碰撞自身
	for (size_t i = 1; i < snake.size(); i++) {
		if (snake[0].first == snake[i].first && snake[0].second == snake[i].second) {
			gameOver = true;
		}
	}
}

int main() {
	srand(time(0));
	Setup();
	
	while (!gameOver) {
		Draw();
		Input();
		Logic();
		Sleep(100); // 控制游戏速度
	}
	
	cout << "游戏结束! 最终得分: " << score << endl;
	return 0;
}
