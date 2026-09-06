#define UNICODE
#define _UNICODE
#include <windows.h>
#include <vector>
#include <ctime>
#include <chrono>
#include <thread>
#include <string>


#define WIDTH 100
#define HEIGHT 100
#define BLOCK_SIZE 2

struct Point {
	int x, y;
};

std::vector<Point> snake;
Point food;
int direction = 1;
bool gameOver = false;
int score = 0;
int gameSpeed = 5;

void GenerateFood() {
	food.x = rand() % (WIDTH - 2) + 1;
	food.y = rand() % (HEIGHT - 2) + 1;
}

void Setup() {
	snake.clear();
	snake.push_back({WIDTH/2, HEIGHT/2});
	GenerateFood();
	direction = 1;
	gameOver = false;
	score = 0;
}

std::chrono::milliseconds GetFrameDuration() {
	return std::chrono::milliseconds(200 - (gameSpeed * 15));
}

void Draw(HDC hdc) {
	RECT rect;
	GetClientRect(WindowFromDC(hdc), &rect);
	FillRect(hdc, &rect, (HBRUSH)GetStockObject(WHITE_BRUSH));

	for (const auto& segment : snake) {
		RECT r = {segment.x * BLOCK_SIZE, segment.y * BLOCK_SIZE,
			(segment.x + 1) * BLOCK_SIZE, (segment.y + 1) * BLOCK_SIZE};
		FillRect(hdc, &r, (HBRUSH)GetStockObject(BLACK_BRUSH));
	}

	RECT r = {food.x * BLOCK_SIZE, food.y * BLOCK_SIZE,
		(food.x + 1) * BLOCK_SIZE, (food.y + 1) * BLOCK_SIZE};
	FillRect(hdc, &r, (HBRUSH)GetStockObject(GRAY_BRUSH));

	std::wstring text = L"Score: " + std::to_wstring(score);
	TextOut(hdc, 10, 10, text.c_str(), text.length());
}

void Update() {
	if (gameOver) return;

	Point newHead = snake[0];
	switch (direction) {
		case 1: newHead.x++; break;
		case 2: newHead.x--; break;
		case 3: newHead.y--; break;
		case 4: newHead.y++; break;
	}

	if (newHead.x <= 0 || newHead.x >= WIDTH-1 ||
		newHead.y <= 0 || newHead.y >= HEIGHT-1) {
		gameOver = true;
		return;
	}

	for (const auto& segment : snake) {
		if (segment.x == newHead.x && segment.y == newHead.y) {
			gameOver = true;
			return;
		}
	}

	if (newHead.x == food.x && newHead.y == food.y) {
		snake.insert(snake.begin(), newHead);
		GenerateFood();
		score += 10;
		if (score % 50 == 0 && gameSpeed < 10) gameSpeed++;
	} else {
		snake.insert(snake.begin(), newHead);
		snake.pop_back();
	}
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
	case WM_KEYDOWN:
		switch (wParam) {
			case VK_LEFT: if (direction != 1) direction = 2; break;
			case VK_RIGHT: if (direction != 2) direction = 1; break;
			case VK_UP: if (direction != 4) direction = 3; break;
			case VK_DOWN: if (direction != 3) direction = 4; break;
			case VK_SPACE: if (gameOver) Setup(); break;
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

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
	srand(time(nullptr));

	WNDCLASS wc = {};
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = L"SnakeGame";
	RegisterClass(&wc);

	HWND hwnd = CreateWindowEx(0, L"SnakeGame", L"Snake Game",
		WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
		WIDTH * BLOCK_SIZE + 16, HEIGHT * BLOCK_SIZE + 39, nullptr, nullptr, hInstance, nullptr);

	ShowWindow(hwnd, nShowCmd);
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
}

