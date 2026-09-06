#define UNICODE
#define _UNICODE
#include <ctime>
#include <queue>
#include <deque>
#include <chrono>
#include <thread>
#include <string>
#include <vector>
#include <iostream>
#include <windows.h>
#include <gdiplus.h>
#include <algorithm>
#include <unordered_set>
using namespace Gdiplus;
using namespace std;

#define SNAKE_ALPHA 255 // 蛇的透明度(0-255)
#define FOOD_ALPHA 255 // 食物的透明度(0-255)

int BLOCK_SIZE = 10;
int WIDTH = -1;
int HEIGHT = -1;
struct SnakePoint {
	int x, y;
	bool operator==(const SnakePoint& other) const {
		return x == other.x && y == other.y;
	}
	friend ostream& operator<<(ostream&, const SnakePoint&);
};
ostream& operator<<(ostream& out, const SnakePoint& a) {
	out << "(" << a.x << "," << a.y << ")";
	return out;
}
namespace std {
	template<>
	struct hash<SnakePoint> {
		size_t operator()(const SnakePoint& p) const {
			return std::hash<int>()(p.x) ^ (std::hash<int>()(p.y) << 1);
		}
	};
}
// 全局变量声明
deque<SnakePoint> snake;
deque<SnakePoint> luj;
//deque<SnakePoint> Prediction;
SnakePoint food;


// 函数声明
void Setup();
void Draw(HDC hdc);
void Update();
chrono::milliseconds GetFrameDuration();
int direction = 1;
bool gameOver = false;
int score = 0;
int gameSpeed = 20;

void GenerateFood() {
	bool f;
	do {
		f = false;
		food.x = rand() % (WIDTH - 1);
		food.y = rand() % (HEIGHT - 1);
		for (const SnakePoint& p : snake) {
			f |= (food == p);
		}
	} while (f);
}

void Setup() {
	snake.clear();
	snake.push_back({WIDTH / 2, HEIGHT / 2});
	GenerateFood();
	direction = 1;
	gameOver = false;
	score = 0;
}

chrono::milliseconds GetFrameDuration() {
	return chrono::milliseconds(10);
}


deque<SnakePoint> findPath(const SnakePoint& start, const SnakePoint& target, const deque<SnakePoint>& snakeBody) {

	queue<pair<deque<SnakePoint>, deque<SnakePoint>>> q; // 路径, 蛇身
	q.push({{}, snakeBody});

	while (!q.empty()) {
		deque<SnakePoint> route, snake;
		route = q.front().first;
		snake = q.front().second;
		q.pop();
		// 剪枝一：避免无效搜索
		// 检查蛇头是否是离食物最近的节点
//		bool isClosest = true;
//		const int headDist = abs(snake[0].x - target.x) + abs(snake[0].y - target.y);
//		for (const auto& p : snake) {
//			if (p == snake[0]) continue;
//			if ((abs(p.x - target.x) + abs(p.y - target.y)) < headDist) {
//				isClosest = false;
//				break;
//			}
//		}
		// 如果是最近的节点(途中没有蛇身)，走90度折线
//		if (isClosest) {
//			cout << "直接走90度" << endl;
//			deque<SnakePoint> path;
//			path.push_back(snake[0]);
//			// 先走x方向
//			int dx = (target.x > snake[0].x) ? 1 : -1;
//			SnakePoint temp = snake[0];
//			while (temp.x != target.x) {
//				temp.x += dx;
//				path.push_back(temp);
//			}
//			// 再走y方向
//			int dy = (target.y > temp.y) ? 1 : -1;
//			while (temp.y != target.y) {
//				temp.y += dy;
//				path.push_back(temp);
//			}
//			return path;
//		}


		// 剪枝二：优先搜索方向
		int dx[4]{0, 0, 0, 0};
		int dy[4]{0, 0, 0, 0};
		if (snake[0].x < target.x) { // 如果食物在右边
			// 优先搜索
			dx[0] = 1;
			dx[2] = -1;
		} else {
			dx[0] = -1;
			dx[2] = 1;
		}
		if (snake[0].y < target.y) { // 如果食物在下边
			// 优先搜索
			dy[1] = 1;
			dy[3] = -1;
		} else {
			dy[1] = -1;
			dy[3] = 1;
		}


		if (snake.front().x == target.x && snake.front().y == target.y) {
			return route;
		}
		for (int i = 0; i < 4; ++i) {
			SnakePoint next{snake.front().x + dx[i], snake.front().y + dy[i]};
			if (next.x < 0 || next.x >= WIDTH || next.y < 0 || next.y >= HEIGHT) {
				continue;
			}
			bool cheak = true;
			for (const SnakePoint& p : snake) {
//				if (p == current.second.back()) continue;
//				if (p == current.second.front()) continue;
				if (next == p) {
					cheak = false;
				}
			}
			if (cheak) {
				deque<SnakePoint> newPath = route, newSnake = snake;
				newPath.push_back(next);
				snake.push_front(next);
				snake.pop_back();
				q.push({newPath, newSnake});
			}
		}
	}
	cout << "无路" << endl;
	return {};
}

void Draw(HDC hdc) {
	RECT rect;
	GetClientRect(WindowFromDC(hdc), &rect);
	FillRect(hdc, &rect, (HBRUSH)GetStockObject(BLACK_BRUSH));


	Graphics graphics(hdc);
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);

	SolidBrush snakeBrush(Color(0, 255, 0));

	int i = 1;
	for (const auto& segment : snake) {
		if (i) {
//			 SetCursorPos(segment.x * BLOCK_SIZE, segment.y * BLOCK_SIZE);
			i = 0;
		}
		RectF r(
		(REAL)(segment.x * BLOCK_SIZE),
		(REAL)(segment.y * BLOCK_SIZE),
		(REAL)BLOCK_SIZE,
		(REAL)BLOCK_SIZE
		);
		graphics.FillRectangle(&snakeBrush, r);
	}

	// SetCursorPos(food.x * BLOCK_SIZE, food.y * BLOCK_SIZE);

	// 绘制食物(带透明度)
	SolidBrush foodBrush(Color(255, 0, 0));
	RectF foodRect(
	(REAL)(food.x * BLOCK_SIZE),
	(REAL)(food.y * BLOCK_SIZE),
	(REAL)BLOCK_SIZE,
	(REAL)BLOCK_SIZE
	);
	graphics.FillRectangle(&foodBrush, foodRect);

	wstring text = L"Score: " + to_wstring(score);
	SetTextColor(hdc, RGB(0, 0, 255));
	SetBkMode(hdc, TRANSPARENT);
	TextOut(hdc, 10, 10, text.c_str(), text.length());
}

void Update() {
	if (gameOver) return;
	if (luj.empty()) {
		luj = findPath(snake[0], food, snake);
		for (const SnakePoint& point : luj) {
			cout << point << " ";
		}
		cout << endl;
		luj.pop_front(); // 第一个就是现在所在的位置
	}
	SnakePoint newHead = luj[0];
	luj.pop_front();

	if (newHead.x < 0 || newHead.x >= WIDTH ||
	    newHead.y < 0 || newHead.y >= HEIGHT) {
		gameOver = true;
		cout << "gameOver 出界" << endl;
		return;
	}

	for (const auto& segment : snake) {
		if (segment == snake.back()) continue;
		if (segment == newHead) {
			gameOver = true;
			cout << "gameOver 重叠" << endl;
			return;
		}
	}

	if (newHead.x == food.x && newHead.y == food.y) {
		snake.insert(snake.begin(), newHead);
		GenerateFood();
		score += 10;
		if (score % 50 == 0 && gameSpeed < 10) gameSpeed++;
	} else {
		snake.pop_back(); // 不看尾部
		snake.push_front(newHead);
	}
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
		case WM_KEYDOWN:
			switch (wParam) {
				case VK_SPACE:
					if (gameOver) Setup();
					break;
				case VK_ESCAPE:
					PostQuitMessage(0);
					break;
			}
			break;
		case WM_PAINT: {
			PAINTSTRUCT ps;
			HDC hdc = BeginPaint(hwnd, &ps);
			Draw(hdc);
			EndPaint(hwnd, &ps);
			break;
		}
		case WM_DESTROY:
			PostQuitMessage(0);
			return 0;
	}
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void HideWindow() {
	HWND hwnd = GetConsoleWindow();
	if (hwnd) ShowWindow(hwnd, SW_HIDE);
}


int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
	GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
	GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

	srand(time(nullptr));

	// 获取屏幕尺寸
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	printf("请输入格子的边长：");
	scanf("%d", &BLOCK_SIZE);

	if (HEIGHT == -1 && WIDTH == -1 && BLOCK_SIZE == -1) {
		BLOCK_SIZE = __gcd(screenHeight, screenWidth);
		HEIGHT = screenHeight / BLOCK_SIZE;
		WIDTH = screenWidth / BLOCK_SIZE;
	} else if (HEIGHT == -1 && WIDTH == -1) {
		HEIGHT = screenHeight / BLOCK_SIZE;
		WIDTH = screenWidth / BLOCK_SIZE;
	} else if (HEIGHT == -1 && BLOCK_SIZE == -1) {
		BLOCK_SIZE = screenWidth / WIDTH;
		HEIGHT = screenHeight / BLOCK_SIZE;
	} else if (WIDTH == -1 && BLOCK_SIZE == -1) {
		BLOCK_SIZE = screenHeight / HEIGHT;
		HEIGHT = screenWidth / BLOCK_SIZE;
	} else if (HEIGHT == -1) {
		HEIGHT = screenHeight / BLOCK_SIZE;
	} else if (WIDTH == -1) {
		WIDTH = screenWidth / BLOCK_SIZE;
	} else if (BLOCK_SIZE == -1) {
		BLOCK_SIZE = min(screenHeight / HEIGHT, screenWidth / WIDTH);
	}
	WNDCLASS wc = {};
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = L"SnakeGame";
	RegisterClass(&wc);

	// 创建全屏置顶窗口
	HWND hwnd = CreateWindowEx(
	            WS_EX_TOPMOST | WS_EX_LAYERED,
	            L"SnakeGame",
	            L"Snake Game",
	            WS_POPUP,
	            0, 0,
	            screenWidth, screenHeight,
	            NULL,
	            NULL,
	            hInstance,
	            NULL);

	// 设置透明背景
	SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 0, LWA_COLORKEY);
	ShowWindow(hwnd, nShowCmd);
//	HideWindow();
	UpdateWindow(hwnd);
	Setup();

	MSG msg = {};
	auto nextFrameTime = chrono::steady_clock::now();
	while (true) {
		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT) return 0;
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		Update();
		InvalidateRect(hwnd, nullptr, FALSE);

		nextFrameTime += GetFrameDuration();
		this_thread::sleep_until(nextFrameTime);
	}
	GdiplusShutdown(gdiplusToken);
	return 0;
}

