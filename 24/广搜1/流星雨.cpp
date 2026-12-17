#include <iostream>
#include <stdio.h>
#include <queue>
using namespace std;


int m;
int x, y, t;
int maze[303][303];
bool vis[303][303];
int dir[][2] {
	{0, 1},
	{0, -1},
	{-1, 0},
	{1, 0}
};
bool in(int x, int y) {
	return x >= 0 && x <= 302 && y >= 0 && y <= 302;
}
struct p;
queue<p> q;
struct p {
	int x;
	int y;
	int d;
	p(int xx, int yy, int dd): x(xx), y(yy), d(dd) {}
	p(int xx, int yy): p(xx, yy, 0) {}
	p(): p(0, 0, 0) {}
	bool is_move(int tx, int ty) {
		if (in(tx, ty) && d + 1 < maze[tx][ty] && !vis[tx][ty]) {
			return true;
		}
		return false;
	}
	void move(int tx, int ty) {
		if (is_move(tx, ty)) {
//			printf("move: (%d,%d,%d):%d -> (%d,%d,%d):%d\n", x, y, d, maze[x][y] ,tx, ty, d + 1, maze[tx][ty]);
//			printf("\tadd(%d, %d)", tx, ty);
			q.push(p(tx, ty, d + 1));
			vis[tx][ty] = true;
//			vis[x][y] = true;
		}
//		printf("\n");
	}
};
void set_maze(int x, int y, int t) {
	if (in(x, y)) {
		maze[x][y] = min(maze[x][y], t);
	}
}
void set_mazes(int x, int y, int t) {
	int tx, ty;
	set_maze(x, y, t);
	for (int i = 0; i < 4; i++) {
		tx = x + dir[i][0];
		ty = y + dir[i][1];
		set_maze(tx, ty, t);
	}
}
void bfs() {
	int tx, ty;
	while (q.size()) {
//		printf("q(%d):", q.size());
//		for (int i = 0; i < q.size(); i++) {
//			printf(" (%d,%d)", q.front().x, q.front().y);
//			q.push(q.front());
//			q.pop();
//		}
//		printf("\n");
		p tp = q.front();
		q.pop();
//		printf("(%d,%d):%d\n", tp.x, tp.y, tp.d);
		if (maze[tp.x][tp.y] == 1001) {
			cout << tp.d << endl;
			return;
		}
		for (int i = 0; i < 4; i++) {
			tx = tp.x + dir[i][0];
			ty = tp.y + dir[i][1];
//			printf("\t->> tx:%d + %d\tty:%d + %d\n", tp.x, dir[i][0], tp.y, dir[i][0]);
			tp.move(tx, ty);
		}
	}
	cout << "-1" << endl;
}
int main() {
	for (int i = 0; i < 303; i++) {
		for (int j = 0; j < 303; j++) {
			maze[i][j] = 1001;
		}
	}
	cin >> m;
	while (m--) {
		cin >> x >> y >> t;
		set_mazes(x, y, t);
	}
//	for (int i = 0; i < 6; i++) {
//		for (int j = 0; j < 6; j++) {
//			cout << maze[i][j] << "\t";
//		}
//		cout << "\v";
//	}
	q.push(p(0, 0));
	bfs();
	return 0;
}
