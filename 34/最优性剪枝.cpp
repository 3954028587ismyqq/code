#include <iostream>
using namespace std;


int n, m;
string maze[110];
bool vis[110][110];
int dir[][2] {
	{0, 0},
	{-1, 0},
	{1, 0},
	{0, -1},
	{0, 1}
};
int ans = 0x3fffffff;
bool in(int x, int y) {
	return 1 <= x && x <= n && 1 <= y && y <= m;
}
void dfs(int x, int y, int dep) {
	if (dep >= ans) {
		return;
	}
	if (maze[x][y] == 'T') {
		ans = dep;
		return;
	}
	vis[x][y] = 1;
	for (int i = 1; i <= 4; i++) {
		int tx, ty;
		tx = x + dir[i][0];
		ty = y + dir[i][1];
		if (in(tx, ty) && maze[tx][ty] != '*' && !vis[tx][ty]) {
			dfs(tx, ty, dep + 1);
		}
	}
	vis[x][y] = 0;
}
int main() {
	int sx, sy;
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> maze[i];
		maze[i] = " " + maze[i];
		for (int j = 1; j <= m; j++) {
			if (maze[i][j] == 'S') {
				sx = i;
				sy = j;
			}
		}
	}
	dfs(sx, sy, 0);
	cout << ans << endl;
	return 0;
}
