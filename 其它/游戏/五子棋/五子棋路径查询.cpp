#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <fstream>
#include <bitset>
#include <sstream>
using namespace std;


int dd =0;
enum Piece { EMPTY, BLACK, WHITE };
const int MAX_N = 15;
const int MAX_DEPTH = 8;
struct GameState {
	vector<vector<Piece>> board;
	int depth;
	Piece currentPlayer;
	int lastX, lastY;
	bool operator==(const GameState other) const {
		return board == other.board && currentPlayer == other.currentPlayer;
	}
};
namespace std {
	template<> struct hash<GameState> {
		size_t operator()(const GameState& s) const {
			uint64_t hash = 0;                  // 1. 棋盘状态哈希（行优先遍历）
			for (const auto& row : s.board) {
				for (const auto& piece : row) {
					hash = (hash << 2) + piece; // 每棋子占2位
				}
			}
			// 2. 深度信息（5位）
			hash = (hash << 5) + s.depth;
			// 3. 当前玩家（1位）
			hash = (hash << 1) + (s.currentPlayer % 2);

			// 4. 最后落子位置（X高位4位，Y低位4位）
			hash = (hash << 8) + ((s.lastX << 4) | s.lastY);
			return hash;
		}
	};

};
class GobangSolver {
	private:
		int n;
		unordered_map<string, vector<pair<int, int>>> strategyDB;
		string boardToKey(const vector<vector<Piece>>& board) {
			string key;
			for (const auto& row : board) {
				for (auto p : row) {
					key += to_string(p);
				}
			}
			return key;
		}

		bool checkWin(const vector<vector<Piece>>& board, int x, int y) {
			int directions[4][2] = {{1, 0}, {0, 1}, {1, 1}, {1, -1}};
			for (auto &dir : directions) {
				int count = 1;
				for (int step = 1; step <= 4; ++step) {
					int nx = x + dir[0] * step, ny = y + dir[1] * step;
					if (nx < 0 || nx >= n || ny < 0 || ny >= n || board[nx][ny] != board[x][y]) break;
					count++;
				}
				for (int step = 1; step <= 4; ++step) {
					int nx = x - dir[0] * step, ny = y - dir[1] * step;
					if (nx < 0 || nx >= n || ny < 0 || ny >= n || board[nx][ny] != board[x][y]) break;
					count++;
				}
				if (count >= 5) return true;
			}
			return false;
		}

		void saveStrategy(const string &key, int x, int y) {
			strategyDB[key].emplace_back(x, y);
		}

	public:
		GobangSolver(int size) : n(size) {}

		// 使用广度优先搜索生成所有状态
		void generateAllStates(int maxDepth) {
			unordered_map<GameState, bool> vis;
			queue<GameState> stateQueue;
			GameState initialState;
			initialState.board = vector<vector<Piece>>(n, vector<Piece>(n, EMPTY));
			initialState.depth = 0;
			initialState.currentPlayer = BLACK;
			initialState.lastX = -1;
			initialState.lastY = -1;
			stateQueue.push(initialState);

			while (!stateQueue.empty()) {
				GameState current = stateQueue.front();
				if (current.depth > dd) {
					dd = current.depth;
					cout << dd << endl;
				}
				stateQueue.pop();

//			if (current.depth > maxDepth) continue;
				if (current.lastX != -1 && checkWin(current.board, current.lastX, current.lastY)) continue;

				string key = boardToKey(current.board);
				if (current.lastX != -1) {
					saveStrategy(key, current.lastX, current.lastY);
				}

				for (int i = 0; i < n; ++i) {
					for (int j = 0; j < n; ++j) {
						if (current.board[i][j] == EMPTY) {
							GameState newState = current;
							newState.board[i][j] = newState.currentPlayer;
							newState.depth++;
							newState.currentPlayer = (newState.currentPlayer == BLACK) ? WHITE : BLACK;
							newState.lastX = i;
							newState.lastY = j;
							if (!vis[newState]) {
								vis[newState] = 1;
								stateQueue.push(newState);
							}
						}
					}
				}
			}
		}

		// 保存压缩的策略数据库
		void saveCompressed() {
			ofstream out("gobang_compressed.gc", ios::binary);
			for (const auto& [key, moves] : strategyDB) {
				vector<vector<int>> board(n, vector<int>(n));
				stringstream ss(key);
				for (int i = 0; i < n; ++i) {
					for (int j = 0; j < n; ++j) {
						char c;
						ss >> c;
						board[i][j] = static_cast<int>(c) - '0';
					}
				}

				// 存储棋盘数据
				for (const auto& row : board) {
					for (int val : row) {
						bitset<2> bits(val);
						out.write(reinterpret_cast<const char*>(&bits), sizeof(bits));
					}
				}

				// 存储移动策略数量
				uint8_t count = moves.size();
				out.write(reinterpret_cast<const char*>(&count), sizeof(count));

				// 存储具体移动位置
				for (const auto& [x, y] : moves) {
					out.write(reinterpret_cast<const char*>(&x), sizeof(x));
					out.write(reinterpret_cast<const char*>(&y), sizeof(y));
				}
			}
			out.close();
		}

		// 查询策略
		vector<pair<int, int>> queryStrategy(const vector<vector<int>> &currentBoard) {
			string key;
			for (const auto& row : currentBoard) {
				for (int p : row) {
					key += to_string(p);
				}
			}
			return strategyDB[key];
		}

		void printStrategyCount() {
			cout << "Generated " << strategyDB.size() << " unique strategies" << endl;
		}
};

int main() {
	int n = 5; // 棋盘大小
	int depth = 10000000000000; // 枚举深度

	GobangSolver solver(n);
	solver.generateAllStates(depth);
	solver.printStrategyCount();
	solver.saveCompressed();

	// 示例查询
	vector<vector<int>> testBoard = {
		{0, 0, 0, 0, 0},
		{0, 1, 0, 0, 0},
		{0, 0, 2, 0, 0},
		{0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0}
	};
	auto strategies = solver.queryStrategy(testBoard);
	cout << "Available strategies: ";
	for (const auto& [x, y] : strategies) {
		cout << "(" << x << "," << y << ") ";
	}
	return 0;
}

