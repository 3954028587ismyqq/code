#include <cstdio>
#include <iostream>
#include <algorithm>
#include <string>
#include <array>
using namespace std;
int n, m, x, y;
int cnt = 0;
char maze[1005][1005];
/*
 */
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
	maze[x][y] = '.';
	for (int i = 1; i <= 4; i++) {
		int tx = x + dir[i][0];
		int ty = y + dir[i][1];
		if (!in(tx, ty) || maze[tx][ty] == '.') {
			continue;
		}
		dfs(tx, ty);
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
//			cout << "\ti=" << i << " j=" << j << " maze[i][j]:" << maze[i][j] << endl;
			if (maze[i][j] == '#') {
				cnt++;
				dfs(i, j);
//				cout << "#######################" << cnt << endl;
//				for (int i = 1; i <= n; i++) {
//					for (int j = 1; j <= m; j++) {
//						cout << maze[i][j];
//					}
//					cout << endl;
//				}
			}
		}
	}
	cout << cnt << endl;
	return 0;
}
/*
5 6
.#....
..#...
..#..#
...##.
.#....

10 9
...#.#.#.
.#.####..
..##.....
######...
#..###...
.###.#.##
##..#..#.
..##.##..
##....##.
#.##.#...


3 2
...
...

*/
