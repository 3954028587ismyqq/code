#include <iostream>
#include <stdio.h>
#include <queue>
using namespace std;


int cnt = 0;
int n, m, sx, sy;
int x, y, t;
char maze[105][105];
int dir[][2] {
	{-1, 1},
	{1, -1},
	{-1, -1},
	{1, 1},
	{0, 1},
	{1, 0},
	{0, -1},
	{-1, 0}
};
bool in(int x, int y) {
	return x >= 1 && x <= n && y >= 1 && y <= m;
}
struct p {
	int x;
	int y;
	int d;
	p(int xx, int yy, int dd): x(xx), y(yy), d(dd) {}
	p(int xx, int yy): p(xx, yy, 0) {}
	p(): p(0, 0, 0) {}
};
queue<p> q;
int mm[105][105];
void printmm() {
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			printf("%2d ",mm[i][j]);
		}
		cout << endl;
	}
}

void bfs() {
	int tx, ty;
	while (q.size()) {
//		cout<<"\n-------"<<endl;
//		printmm();
//		cout<<"-------"<<endl;
		p it = q.front();
		q.pop();
		for (int i = 0; i < 8; i++) {
			tx = it.x + dir[i][0];
			ty = it.y + dir[i][1];
//				printf("\t->> tx:%d + %d\tty:%d + %d\n", it.x, dir[i][0], it.y, dir[i][0]);
			if (in(tx, ty) && maze[tx][ty] == '.') {
				cnt = it.d + 1;
				q.push(p(tx, ty, it.d + 1));
				mm[tx][ty]= it.d+1;
				maze[tx][ty] = 'M';
			}
		}
	}
}
int main() {
//	freopen("test.in","r",stdin);
	cin >> m >> n >> sy >> sx;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> maze[i][j];
			mm[i][j] = 99;
		}
	}
	sx = n + 1 - sx;
//	printf("\n");
	q.push(p(sx, sy, 0));
	maze[sx][sy] = 'M';
	bfs();
	cout << cnt << endl;
//	printmm();
	return 0;
}
/*
10 15 2 10
 *.........
 ..........
 ..........
 ......*...
 ..........
 ......*...
 ..........
 .......*..
 ..........
 ..........
 ..........
 ....*.....
 ..........
 ..........
 ..........
 
7 7
6 1
 ..*....
 *..**..
 .***.*.
 ....*.*
 ..*....
 ......*
 **.....
*/
