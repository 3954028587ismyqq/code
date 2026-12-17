#include <iostream>
#include <queue>
#include <tuple>
using namespace std;


int n, m, sx, sy;
bool vis[310][310];
char maze[310][310];
queue<tuple<int, int, int>> q;
pair<pair<int, int>, pair<int, int>> a[256];
void push(const int& x, const int& y, const int& step) {
	if (maze[x][y] == '#') {
//		if (x == 5)
//			printf("\t\033[31m%d %d %d\033[0m\n", x, y, step);
		return;
	} else if (maze[x][y] == '@') {
		cout << step << endl;
		exit(0);
	} else if (maze[x][y] >= 'A' && maze[x][y] <= 'Z') {
		auto&[p1, p2] = a[maze[x][y]];
		auto&[x1, y1] = p1;
		auto&[x2, y2] = p2;
		if (x == x1 && y == y1) q.push({x2, y2, step});
		else if (x == x2 && y == y2) q.push({x1, y1, step});
	} else if (!vis[x][y]) {
		vis[x][y] = 1;
		q.push({x, y, step});
	}
//	if (x == 5)
//		printf("\t\033[32m%d %d %d\033[0m\n", x, y, step);
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> maze[i][j];
			if (maze[i][j] == '=') sx = i, sy = j;
			if (maze[i][j] >= 'A' && maze[i][j] <= 'Z') {
				auto&[p1, p2] = a[maze[i][j]];
				auto&[x1, y1] = p1;
				auto&[x2, y2] = p2;
				if (!(x1 | x2)) x1 = i, y1 = j;
				else x2 = i, y2 = j;
			}
		}
	}
//	printf("   01 02 03 04 05 06 07 08 09 10 11 12 13 14\n");
//	for (int i = 1; i <= n; i++) {
//		printf("%2d ", i);
//		for (int j = 1; j <= m; j++) {
//			printf("%c  ", maze[i][j]);
//		}
//		printf("\n");
//	}
	push(sx, sy, 0);
	while (q.size()) {
		auto[x, y, step] = q.front();
//		if (x == 5) printf("\033[33m%d %d %d\033[0m", x, y, step);
//		else printf("%d %d %d", x, y, step);
//		printf("\t\t%d\n", q.size());
		q.pop();
		if (x - 1 >= 1) push(x - 1, y, step + 1);
		if (x + 1 <= n) push(x + 1, y, step + 1);
		if (y - 1 >= 1) push(x, y - 1, step + 1);
		if (y + 1 <= m) push(x, y + 1, step + 1);
	}
	return 0;
}
/*
11 14
..#.#.........
..........#...
##......#...#.
#..#.....###..
.=.........@..
...#...#.#..#.
....#.#.#.....
....#.#...#..#
........A#.#..
A###.#........
##...#..###.##
*/
