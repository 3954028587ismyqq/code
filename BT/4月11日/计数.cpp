#include <algorithm>
#include <iostream>
#include <string>
using namespace std;


int n, m, ans = 0;
char maze[205][205];
int dir[][2] {
	{1, 0},
	{-1, 0},
	{0, 1},
	{0, -1}
};
bool in(int x, int y) {
	return 1 <= x && x <= n && 1 <= y && y <= m;
}
void dfs(int x, int y) {
	maze[x][y] = '#';
	for (int i = 0; i < 4; i++) {
		int dx, dy;
		dx = x + dir[i][0];
		dy = y + dir[i][1];
		if (in(dx, dy) && maze[dx][dy] == '.') {
			dfs(dx, dy);
		}
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> maze[i][j];
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (maze[i][j] == '.') {
				ans++;
				dfs(i, j);
			}
		}
	}
	cout << ans << endl;
	return 0;
}
