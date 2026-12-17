#include <iostream>
using namespace std;


int n, m, x, y, v, c;
int maze[1005][1005];
int dp[1005][1005];
int dir[][2] {
	{1, 0},
	{-1, 0},
	{0, 1},
	{0, -1}
};
void print() {
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cout << dp[i][j] << "\t";
		}
		cout << endl;
	}
	cout << endl;
}
void do_dp(int x, int y) {
//	printf("\t\t\tdp[%d][%d] = %d\n", x, y, dp[x][y]);
	int maxv = 0;
	for (int i = 0; i < 4; i++) {
		maxv = max(maxv, dp[x + dir[i][0]][y + dir[i][1]]);
	}
	dp[x][y] += min(maxv + maze[x][y], c);
//	print();
}
int main() {
	cin >> n >> m >> x >> y >> v >> c;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> maze[i][j];
		}
	}
	maze[x][y] = v;
	dp[x][y] = v;
//	print();
	for (int i = x; i <= n; i++) {
		for (int j = y; j <= m; j++) {
			do_dp(i, j);
		}
		for (int j = y - 1; j >= 1; j--) {
			do_dp(i, j);
		}
	}
	for (int i = x - 1; i >= 0; i--) {
		for (int j = y; j <= m; j++) {
			do_dp(i, j);
		}
		for (int j = y - 1; j >= 1; j--) {
			do_dp(i, j);
		}
	}
	int ans = max(dp[1][1], max(dp[1][m], max(dp[n][1], dp[n][m])));
	cout << (ans == 0 ? -1 : ans) << endl;
	return 0;
}
/*
4 4 2 2 1 3
1 1 1 1
1 1 1 1
1 1 1 1
1 1 1 1



*/
