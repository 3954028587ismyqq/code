#include <unordered_map>
#include <iostream>
#include <array>
#include <cmath>
using namespace std;


struct game {
	size_t dep{0};
	array<array<int, 3>, 3> board;
	int check() const {
		/*
		0: 不能直接决策
		1: 当前为必胜状态
		3: 当前为平局状态
		*/
		int player = dep % 2 + 1;
		for (int i = 0; i < 3; i++) {
			// 行
			if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
				if (board[i][1]) {
					return 1; // 只有刚下完的人才可能赢(正常博弈)以下同理
				}
			}
			// 列
			if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
				if (board[1][i]) {
					return 1;
				}
			}
		}
		if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
			if (board[1][1]) {
				return 1;
			}
		}
		if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
			if (board[1][1]) {
				return 1;
			}
		}
		// 如果无法再放下棋子, 且没有人三连, 则为平局
		if (dep == 9) return 3;
		else return 0; // 什么都判断不出来
	}
	bool operator==(const game& o) const noexcept {
		return board == o.board;
	}
};
struct GameHash {
	size_t operator()(const game& p) const noexcept {
		size_t res = 0;
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				res += pow(3, i * 3 + j) * p.board[i][j];
			}
		}
		return res;
	}
};
unordered_map<game, int, GameHash> f;
int dp(game& x) {
	/*
	对于局面x, 先手所面临的局面
	1: 当前为必胜状态
	2: 当前为必败状态
	3: 当前为平局状态
	*/
	if (f.count(x)) return f[x];
	int player = x.dep % 2 + 1;
	int c[4]{0}, t;
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			if (!x.board[i][j]) {
				cout << "e " << GameHash{}(x) << " ";
				x.dep++;
				x.board[i][j] = player;
				t = x.check();
				if (!t) t = dp(x);
				else c[t]++;
				cout << GameHash{}(x) << "\n";
				x.board[i][j] = 0;
				x.dep--;
			}
		}
	}
	if (c[2]) f[x] = 1; // 能使对手必败,我必胜
	else if (c[3]) f[x] = 3; // 能平局，优于输给对手的选择,当前为平局局面
	else f[x] = 2; // 没有别的选择,只能让对手赢,我必输
	cout << "c " << f[x] << "\n";
	return f[x];
}
int main() {
	game a{};
	cout << dp(a) << endl;
	return 0;
}
