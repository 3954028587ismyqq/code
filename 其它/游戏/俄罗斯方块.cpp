
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <vector>
#include <ctime>
#include <chrono>
#include <thread>
#include <string>
#include <gdiplus.h>
using namespace Gdiplus;

#define BOARD_WIDTH 10
#define BOARD_HEIGHT 20
#define BLOCK_SIZE 3
#define TETRIS_ALPHA 180

enum TetrominoType { I, O, T, S, Z, J, L };
struct MyPoint { int x, y; };

class Tetromino {
public:
	TetrominoType type;
	std::vector<MyPoint> blocks;
	int rotation = 0;
	MyPoint position = { BOARD_WIDTH/2-1, 0 };

	Tetromino(TetrominoType t) : type(t) {
		switch(type) {
			case I: blocks = {{0,0},{1,0},{2,0},{3,0}}; break;
			case O: blocks = {{0,0},{1,0},{0,1},{1,1}}; break;
			case T: blocks = {{0,0},{1,0},{2,0},{1,1}}; break;
			case S: blocks = {{1,0},{2,0},{0,1},{1,1}}; break;
			case Z: blocks = {{0,0},{1,0},{1,1},{2,1}}; break;
			case J: blocks = {{0,0},{0,1},{1,1},{2,1}}; break;
			case L: blocks = {{2,0},{0,1},{1,1},{2,1}}; break;
		}
	}

	void Rotate() {
		for(auto& block : blocks) {
			int x = block.x;
			block.x = -block.y;
			block.y = x;
		}
	}
};

std::vector<std::vector<int>> board(BOARD_HEIGHT, std::vector<int>(BOARD_WIDTH, 0));
Tetromino* currentPiece = nullptr;
Tetromino* nextPiece = nullptr;
int score = 0;
bool gameOver = false;
int gameSpeed = 1;

Color GetTetrominoColor(TetrominoType type) {
	switch(type) {
		case I: return Color(TETRIS_ALPHA, 0, 255, 255);   // Cyan
		case O: return Color(TETRIS_ALPHA, 255, 255, 0);   // Yellow
		case T: return Color(TETRIS_ALPHA, 128, 0, 128);   // Purple
		case S: return Color(TETRIS_ALPHA, 0, 255, 0);     // Green
		case Z: return Color(TETRIS_ALPHA, 255, 0, 0);     // Red
		case J: return Color(TETRIS_ALPHA, 0, 0, 255);     // Blue
		case L: return Color(TETRIS_ALPHA, 255, 165, 0);   // Orange
	}
	return Color(TETRIS_ALPHA, 255, 255, 255);
}

void NewPiece() {
	if(nextPiece) {
		currentPiece = nextPiece;
		nextPiece = new Tetromino(static_cast<TetrominoType>(rand() % 7));
	} else {
		currentPiece = new Tetromino(static_cast<TetrominoType>(rand() % 7));
		nextPiece = new Tetromino(static_cast<TetrominoType>(rand() % 7));
	}
	currentPiece->position = {BOARD_WIDTH/2-1, 0};
}

bool IsValidPosition(const Tetromino& piece) {
	for(const auto& block : piece.blocks) {
		int x = piece.position.x + block.x;
		int y = piece.position.y + block.y;
		if(x < 0 || x >= BOARD_WIDTH || y >= BOARD_HEIGHT || (y >= 0 && board[y][x] != 0))
			return false;
	}
	return true;
}

void MergePiece() {
	for(const auto& block : currentPiece->blocks) {
		int x = currentPiece->position.x + block.x;
		int y = currentPiece->position.y + block.y;
		if(y >= 0) board[y][x] = currentPiece->type + 1;
	}
}

void ClearLines() {
	int linesCleared = 0;
	for(int y = BOARD_HEIGHT-1; y >= 0; --y) {
		bool lineComplete = true;
		for(int x = 0; x < BOARD_WIDTH; ++x) {
			if(board[y][x] == 0) {
				lineComplete = false;
				break;
			}
		}
		if(lineComplete) {
			board.erase(board.begin() + y);
			board.insert(board.begin(), std::vector<int>(BOARD_WIDTH, 0));
			linesCleared++;
			y++; // Recheck this row
		}
	}
	score += linesCleared * linesCleared * 100;
	if(score / 1000 > gameSpeed && gameSpeed < 10) gameSpeed++;
}

void Draw(HDC hdc) {
	RECT rect;
	GetClientRect(WindowFromDC(hdc), &rect);
	FillRect(hdc, &rect, (HBRUSH)GetStockObject(BLACK_BRUSH));

	Graphics graphics(hdc);
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);

	// Draw board
	for(int y = 0; y < BOARD_HEIGHT; ++y) {
		for(int x = 0; x < BOARD_WIDTH; ++x) {
			if(board[y][x] != 0) {
				SolidBrush brush(GetTetrominoColor(static_cast<TetrominoType>(board[y][x]-1)));
				RectF r((REAL)(x * BLOCK_SIZE), (REAL)(y * BLOCK_SIZE),
					(REAL)BLOCK_SIZE, (REAL)BLOCK_SIZE);
				graphics.FillRectangle(&brush, r);
			}
		}
	}

	// Draw current piece
	if(currentPiece) {
		SolidBrush brush(GetTetrominoColor(currentPiece->type));
		for(const auto& block : currentPiece->blocks) {
			int x = currentPiece->position.x + block.x;
			int y = currentPiece->position.y + block.y;
			if(y >= 0) {
				RectF r((REAL)(x * BLOCK_SIZE), (REAL)(y * BLOCK_SIZE),
					(REAL)BLOCK_SIZE, (REAL)BLOCK_SIZE);
				graphics.FillRectangle(&brush, r);
			}
		}
	}

	// Draw next piece preview
	if(nextPiece) {
		SolidBrush brush(GetTetrominoColor(nextPiece->type));
		for(const auto& block : nextPiece->blocks) {
			RectF r((REAL)(BOARD_WIDTH * BLOCK_SIZE + 20 + block.x * BLOCK_SIZE),
				(REAL)(20 + block.y * BLOCK_SIZE),
				(REAL)BLOCK_SIZE, (REAL)BLOCK_SIZE);
			graphics.FillRectangle(&brush, r);
		}
	}

	// Draw score and game info
	std::wstring scoreText = L"Score: " + std::to_wstring(score);
	std::wstring speedText = L"Speed: " + std::to_wstring(gameSpeed);
	SetTextColor(hdc, RGB(255, 255, 255));
	SetBkMode(hdc, TRANSPARENT);
	TextOut(hdc, BOARD_WIDTH * BLOCK_SIZE + 20, 150, scoreText.c_str(), scoreText.length());
	TextOut(hdc, BOARD_WIDTH * BLOCK_SIZE + 20, 180, speedText.c_str(), speedText.length());

	if(gameOver) {
		std::wstring gameOverText = L"GAME OVER - Press SPACE to restart";
		TextOut(hdc, 50, BOARD_HEIGHT * BLOCK_SIZE / 2 - 20,
			gameOverText.c_str(), gameOverText.length());
	}
}

void Update() {
	if(gameOver) return;

	if(!currentPiece) NewPiece();

	Tetromino temp = *currentPiece;
	temp.position.y++;

	if(IsValidPosition(temp)) {
		currentPiece->position = temp.position;
	} else {
		MergePiece();
		ClearLines();
		delete currentPiece;
		currentPiece = nullptr;

		// Check if new piece can be placed
		Tetromino testPiece(static_cast<TetrominoType>(0));
		testPiece.position = {BOARD_WIDTH/2-1, 0};
		if(!IsValidPosition(testPiece)) {
			gameOver = true;
		}
	}
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch(uMsg) {
	case WM_KEYDOWN:
		if(gameOver && wParam == VK_SPACE) {
			board = std::vector<std::vector<int>>(BOARD_HEIGHT, std::vector<int>(BOARD_WIDTH, 0));
			delete currentPiece; currentPiece = nullptr;
			delete nextPiece; nextPiece = nullptr;
			score = 0;
			gameSpeed = 1;
			gameOver = false;
			break;
		}

		if(!currentPiece || gameOver) break;

		switch(wParam) {
			case VK_LEFT: {
				Tetromino temp = *currentPiece;
				temp.position.x--;
				if(IsValidPosition(temp)) currentPiece->position = temp.position;
				break;
			}
			case VK_RIGHT: {
				Tetromino temp = *currentPiece;
				temp.position.x++;
				if(IsValidPosition(temp)) currentPiece->position = temp.position;
				break;
			}
			case VK_DOWN: {
				Tetromino temp = *currentPiece;
				temp.position.y++;
				if(IsValidPosition(temp)) currentPiece->position = temp.position;
				break;
			}
			case VK_UP: {
				Tetromino temp = *currentPiece;
				temp.Rotate();
				if(IsValidPosition(temp)) currentPiece->Rotate();
				break;
			}
			case VK_SPACE: { // Hard drop
				while(true) {
					Tetromino temp = *currentPiece;
					temp.position.y++;
					if(!IsValidPosition(temp)) break;
					currentPiece->position = temp.position;
				}
				Update(); // Force immediate placement
				break;
			}
		case VK_ESCAPE:
			PostQuitMessage(0);
			break;
		}
		InvalidateRect(hwnd, NULL, FALSE);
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
	GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
	GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

	srand(time(nullptr));

	WNDCLASS wc = {};
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = L"TetrisGame";
	RegisterClass(&wc);

	int windowWidth = (BOARD_WIDTH + 6) * BLOCK_SIZE;
	int windowHeight = BOARD_HEIGHT * BLOCK_SIZE;

	HWND hwnd = CreateWindowEx(
		WS_EX_TOPMOST | WS_EX_LAYERED,
		L"TetrisGame",
		L"Tetris Game",
		WS_POPUP,
		0, 0,
		windowWidth, windowHeight,
		NULL,
		NULL,
		hInstance,
		NULL);

	// …Ë÷√Õ∏√˜±≥æ∞
	SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 0, LWA_COLORKEY);
	ShowWindow(hwnd, nShowCmd);
	UpdateWindow(hwnd);

	MSG msg = {};
	auto nextFrameTime = std::chrono::steady_clock::now();
	while(true) {
		while(PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
			if(msg.message == WM_QUIT) {
				delete currentPiece;
				delete nextPiece;
				GdiplusShutdown(gdiplusToken);
				return 0;
			}
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		Update();
		InvalidateRect(hwnd, nullptr, FALSE);

		nextFrameTime += std::chrono::milliseconds(500 - (gameSpeed * 40));
		std::this_thread::sleep_until(nextFrameTime);
	}
}

