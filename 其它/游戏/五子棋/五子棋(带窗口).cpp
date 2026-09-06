
#include <windows.h>
#include <tchar.h>
#include <vector>
#include <string>

const int BOARD_SIZE = 10;
const int CELL_SIZE = 20;
const int BOARD_OFFSET = 30;

enum class Piece { EMPTY, BLACK, WHITE };
enum class GameState { PLAYING, BLACK_WIN, WHITE_WIN, DRAW };

class Board {
private:
	std::vector<std::vector<Piece>> grid;
public:
	Board() : grid(BOARD_SIZE, std::vector<Piece>(BOARD_SIZE, Piece::EMPTY)) {}
	
	void reset() {
		for (auto& row : grid) {
			std::fill(row.begin(), row.end(), Piece::EMPTY);
		}
	}
	
	bool placePiece(int x, int y, Piece piece) {
		if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE || grid[x][y] != Piece::EMPTY) {
			return false;
		}
		grid[x][y] = piece;
		return true;
	}
	
	Piece getPiece(int x, int y) const {
		if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
			return Piece::EMPTY;
		}
		return grid[x][y];
	}
	
	bool checkFiveInARow(int x, int y) const {
		Piece current = grid[x][y];
		if (current == Piece::EMPTY) return false;
		
		int directions[4][2] = {{1,0}, {0,1}, {1,1}, {1,-1}};
		
		for (auto& dir : directions) {
			int count = 1;
			for (int i = 1; i < 5; i++) {
				int nx = x + dir[0] * i;
				int ny = y + dir[1] * i;
				if (getPiece(nx, ny) != current) break;
				count++;
			}
			for (int i = 1; i < 5; i++) {
				int nx = x - dir[0] * i;
				int ny = y - dir[1] * i;
				if (getPiece(nx, ny) != current) break;
				count++;
			}
			if (count >= 5) return true;
		}
		return false;
	}
};

class GomokuGame {
private:
	Board board;
	GameState state;
	Piece currentPlayer;
	HWND hwnd;
public:
	GomokuGame(HWND hwnd) : state(GameState::PLAYING), currentPlayer(Piece::BLACK), hwnd(hwnd) {}
	
	void startNewGame() {
		board.reset();
		state = GameState::PLAYING;
		currentPlayer = Piece::BLACK;
		InvalidateRect(hwnd, NULL, TRUE);
	}
	
	void handleClick(int x, int y) {
		if (state != GameState::PLAYING) return;
		
		int boardX = (x - BOARD_OFFSET) / CELL_SIZE;
		int boardY = (y - BOARD_OFFSET) / CELL_SIZE;
		
		if (boardX >= 0 && boardX < BOARD_SIZE && boardY >= 0 && boardY < BOARD_SIZE) {
			if (board.placePiece(boardX, boardY, currentPlayer)) {
				if (board.checkFiveInARow(boardX, boardY)) {
					state = (currentPlayer == Piece::BLACK) ? GameState::BLACK_WIN : GameState::WHITE_WIN;
				} else {
					currentPlayer = (currentPlayer == Piece::BLACK) ? Piece::WHITE : Piece::BLACK;
				}
				InvalidateRect(hwnd, NULL, TRUE);
			}
		}
	}
	
	void draw(HDC hdc) {
		// 绘制棋盘
		HPEN hPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
		HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
		
		for (int i = 0; i < BOARD_SIZE; i++) {
			// 横线
			MoveToEx(hdc, BOARD_OFFSET, BOARD_OFFSET + i * CELL_SIZE, NULL);
			LineTo(hdc, BOARD_OFFSET + (BOARD_SIZE - 1) * CELL_SIZE, BOARD_OFFSET + i * CELL_SIZE);
			// 竖线
			MoveToEx(hdc, BOARD_OFFSET + i * CELL_SIZE, BOARD_OFFSET, NULL);
			LineTo(hdc, BOARD_OFFSET + i * CELL_SIZE, BOARD_OFFSET + (BOARD_SIZE - 1) * CELL_SIZE);
		}
		
		// 绘制棋子
		for (int i = 0; i < BOARD_SIZE; i++) {
			for (int j = 0; j < BOARD_SIZE; j++) {
				Piece piece = board.getPiece(i, j);
				if (piece != Piece::EMPTY) {
					HBRUSH hBrush = CreateSolidBrush(piece == Piece::BLACK ? RGB(0, 0, 0) : RGB(255, 255, 255));
					HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
					
					Ellipse(hdc, 
						BOARD_OFFSET + i * CELL_SIZE - CELL_SIZE / 3,
						BOARD_OFFSET + j * CELL_SIZE - CELL_SIZE / 3,
						BOARD_OFFSET + i * CELL_SIZE + CELL_SIZE / 3,
						BOARD_OFFSET + j * CELL_SIZE + CELL_SIZE / 3);
					
					SelectObject(hdc, hOldBrush);
					DeleteObject(hBrush);
				}
			}
		}
		
		SelectObject(hdc, hOldPen);
		DeleteObject(hPen);
		
		// 显示游戏状态
		RECT rect;
		GetClientRect(hwnd, &rect);
		rect.top = BOARD_OFFSET + BOARD_SIZE * CELL_SIZE + 20;
		HFONT hFont = CreateFont(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
			OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, _T("Arial"));
		HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);
		
		std::string status;
		switch (state) {
		case GameState::PLAYING:
			status = currentPlayer == Piece::BLACK ? "当前回合: 黑方" : "当前回合: 白方";
			break;
		case GameState::BLACK_WIN:
			status = "游戏结束! 黑方获胜!";
			break;
		case GameState::WHITE_WIN:
			status = "游戏结束! 白方获胜!";
			break;
		case GameState::DRAW:
			status = "游戏结束! 平局!";
			break;
		}
		
		DrawText(hdc, status.c_str(), -1, &rect, DT_CENTER);
		
		SelectObject(hdc, hOldFont);
		DeleteObject(hFont);
	}
};

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	static GomokuGame* pGame = nullptr;
	
	switch (msg) {
	case WM_CREATE:
		pGame = new GomokuGame(hwnd);
		break;
		
		case WM_LBUTTONDOWN: {
			int x = LOWORD(lParam);
			int y = HIWORD(lParam);
			if (pGame) pGame->handleClick(x, y);
			break;
		}
		
		case WM_PAINT: {
			PAINTSTRUCT ps;
			HDC hdc = BeginPaint(hwnd, &ps);
			if (pGame) pGame->draw(hdc);
			EndPaint(hwnd, &ps);
			break;
		}
		
	case WM_KEYDOWN:
		if (wParam == VK_F2 && pGame) {
			pGame->startNewGame();
		}
		break;
		
	case WM_DESTROY:
		delete pGame;
		PostQuitMessage(0);
		break;
		
		default:
			return DefWindowProc(hwnd, msg, wParam, lParam);
	}
	return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	const TCHAR* className = _T("GomokuWindowClass");
	
	WNDCLASS wc = {};
	wc.lpfnWndProc = WndProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = className;
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	
	if (!RegisterClass(&wc)) {
		MessageBox(NULL, _T("窗口类注册失败!"), _T("错误"), MB_ICONERROR);
		return 0;
	}
	
	int windowWidth = BOARD_OFFSET * 2 + BOARD_SIZE * CELL_SIZE;
	int windowHeight = BOARD_OFFSET * 2 + BOARD_SIZE * CELL_SIZE + 100;
	
	HWND hwnd = CreateWindow(className, _T("五子棋游戏"),
		WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
		CW_USEDEFAULT, CW_USEDEFAULT, windowWidth, windowHeight,
		NULL, NULL, hInstance, NULL);
	
	if (!hwnd) {
		MessageBox(NULL, _T("窗口创建失败!"), _T("错误"), MB_ICONERROR);
		return 0;
	}
	
	
	SetWindowLong(hwnd, GWL_EXSTYLE, GetWindowLong(hwnd, GWL_EXSTYLE) | WS_EX_LAYERED); // 开启透明功能
//	SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE); // 置顶
//	SetLayeredWindowAttributes(hwnd, RGB(255, 255, 255), 0, LWA_COLORKEY); // 抠色
	SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 100, LWA_ALPHA); // 半透明
	
	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);
	
	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	
	return (int)msg.wParam;
}

