#include <cstdio>
#include <iostream>
#include <algorithm>
#include <string>
#include <array>
using namespace std;


int n, m, x, y;
int cnt = 0;
char maze[1005][1005];
int dir[5][2] {
	{-1, -1},
	{0, -1},
	{0, 1},
	{-1, 0},
	{1, 0}
};
bool in(int x, int y) {
	return x >= 1 && x <= n && y >= 1 && y <= m;
}
void dfs(int x, int y) {
	//	cout << x << " " << y << endl;
	cnt++;
	maze[x][y] = '#';
	for (int i = 1; i <= 4; i++) {
		int tx = x + dir[i][0];
		int ty = y + dir[i][1];
		if (!in(tx, ty) || maze[tx][ty] == '#') {
			continue;
		}
		dfs(tx, ty);
	}
}
int main() {
	while(1) {
		cin >> m >> n;
		if(m+n == 0){
			break;
		}
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= m; j++) {
				cin >> maze[i][j];
			}
		}
		cnt=0;
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= m; j++) {
				if (maze[i][j] == '@') {
					dfs(i, j);
				}
			}
		}
		cout << cnt << endl;
	}
	return 0;
}
/*
11 9
.#.........
.#.#######.
.#.#.....#.
.#.#.###.#.
.#.#..@#.#.
.#.#####.#.
.#.......#.
.#########.
...........
0 0


*/
