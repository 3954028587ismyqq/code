#include <iostream>
using namespace std;


int n, m, t;
string maze[110];
bool vis[110][110];
int dir[][2] {
	{0, 0},
	{-1, 0},
	{1, 0},
	{0, -1},
	{0, 1}
};
bool in(int x, int y) {
	return 1 <= x && x <= n && 1 <= y && y <= m;
}
void dfs(int x, int y, int dep) {
	if (dep > t) {
		return;
	}
	if (maze[x][y] == 'D') {
		cout << "YES" << endl;
		exit(0);
	}
	vis[x][y] = 1;
	for (int i = 1; i <= 4; i++) {
		int tx, ty;
		tx = x + dir[i][0];
		ty = y + dir[i][1];
		if (in(tx, ty) && maze[tx][ty] != 'X' && !vis[tx][ty]) {
			dfs(tx, ty, dep + 1);
		}
	}
	vis[x][y] = 0;
}
int main() {
	int sx, sy, dsum = 0;
	cin >> n >> m >> t;
	for (int i = 1; i <= n; i++) {
		cin >> maze[i];
		maze[i] = " " + maze[i];
		for (int j = 1; j <= m; j++) {
			if (maze[i][j] == 'S') {
				sx = i;
				sy = j;
			}
			if (maze[i][j] == 'D') {
				dsum = i + j;
			}
		}
	}
	if (((sx + sy + dsum) & 1) != (t & 1)) {
		cout << "NO" << endl;
		return 0;
	}
	dfs(sx, sy, 0);
	cout << "NO" << endl;
	return 0;
}
/*
4 4 7
S.X.
..X.
..XD
....
*/
