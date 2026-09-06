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
	friend std::ostream& operator<<(std::ostream&, const SnakePoint&);
};
std::ostream& operator<<(std::ostream& out, const SnakePoint& a) {
	out << "(" << a.x << "," << a.y << ")";
	return out;
}
// 全局变量声明
std::deque<SnakePoint> snake;
std::deque<SnakePoint> luj;
SnakePoint food;


// 函数声明
void Setup();
void Draw(HDC hdc);
void Update();
std::chrono::milliseconds GetFrameDuration();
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

std::chrono::milliseconds GetFrameDuration() {
	return std::chrono::milliseconds(10);
}

vector<int> tracePath(int meet_node, 
	unordered_map<int, SnakePoint>& start_vis,
	unordered_map<int, SnakePoint>& end_vis) {
	vector<int> path;
	// 向起点回溯
	int node = meet_node;
	while (node != -1) {
		path.insert(path.begin(), node);
		node = start_vis[node].predecessor;
	}
	// 向终点延伸（跳过重复的相遇节点）
	node = end_vis[meet_node].predecessor;
	while (node != -1) {
		path.push_back(node);
		node = end_vis[node].predecessor;
	}
	return path;
}

int expand(queue<int>& q, unordered_map<int, SnakePoint>& curr_vis,
	unordered_map<int, SnakePoint>& other_vis, vector<vector<int>>& graph,
	vector<int>& final_path) {
	int size = q.size();
	while (size--) {
		int curr = q.front();
		q.pop();
		
		for (int neighbor : graph[curr]) {
			if (curr_vis.count(neighbor)) continue;
			
			// 记录前驱节点和深度
			curr_vis[neighbor] = {curr_vis[curr].depth + 1, curr};
			
			// 相遇检测
			if (other_vis.count(neighbor)) {
				final_path = tracePath(neighbor, curr_vis, other_vis);
				return curr_vis[curr].depth + 1 + other_vis[neighbor].depth;
			}
			
			q.push(neighbor);
		}
	}
	return -1;
}

vector<int> bidirectionalBFS(int start, int target, vector<vector<int>>& graph) {
	if (start == target) return {start};
	
	queue<int> q_start, q_end;
	unordered_map<int, SnakePoint> visited_start, visited_end;
	vector<int> final_path;
	
	// 初始化双队列（前驱节点初始化为-1）
	q_start.push(start);
	visited_start[start] = {0, -1};
	q_end.push(target);
	visited_end[target] = {0, -1};
	
	while (!q_start.empty() && !q_end.empty()) {
		int res = -1;
		if (q_start.size() <= q_end.size()) {
			res = expand(q_start, visited_start, visited_end, graph, final_path);
		} else {
			res = expand(q_end, visited_end, visited_start, graph, final_path);
		}
		if (!final_path.empty()) return final_path;
	}
	return {}; // 返回空路径表示无解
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
	
	std::wstring text = L"Score: " + std::to_wstring(score);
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
		BLOCK_SIZE = std::__gcd(screenHeight, screenWidth);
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
		BLOCK_SIZE = std::min(screenHeight / HEIGHT, screenWidth / WIDTH);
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
	auto nextFrameTime = std::chrono::steady_clock::now();
	while (true) {
		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT) return 0;
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		
		Update();
		InvalidateRect(hwnd, nullptr, FALSE);
		
		nextFrameTime += GetFrameDuration();
		std::this_thread::sleep_until(nextFrameTime);
	}
	GdiplusShutdown(gdiplusToken);
	return 0;
}

