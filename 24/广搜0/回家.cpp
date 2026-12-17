#include <iostream>
#include <stdio.h>
#include <string>
#include <queue>
#include <cmath>
using namespace std;

int n, m;
int sx, sy;
int jx, jy;
char maze[2005][2005];
bool vis[2005][2005];
int dir[4][2] = {{0, -1}, {-1, 0}, {1, 0}, {0, 1}};
struct p {
	int x;
	int y;
	int d;
	int j;
	bool flag = false;
	vector<p> l;
	int t;
	p(int xx, int yy, int dd, vector<p> v = vector<p>()) {
		x = xx;
		y = yy;
		d = dd;
		l = v;
	}
	p() {};
	bool find(int xx,int yy){
		for(int i=t;i<l.size();i++){
			if (l[i].x == xx && l[i].y == yy){
				return true;
			}
		}
		return false;
	}
};
queue<p> q;
bool in(int x, int y) {
	return 1 <= x && x <= n && 1 <= y && y <= m;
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
			if (maze[i][j] == 'S') {
				sx = i, sy = j;
			} else if (maze[i][j] == 'T') {
				jx = i, jy = j;
			}
		}
	}
//	cout << sx << " " << sy << endl;
	q.push(p(sx, sy, 0, vector<p> {p(sx, sy, 0)}));
	while (!q.empty()) {
		p tp = q.front();
		q.pop();
		if ((vis[tp.x][tp.y] && tp.flag == false) || (tp.flag == true && tp.find(tp.x,tp.y))) {
			continue;
		}
		printf("(%d,%d) %d %c %d\n",tp.x ,tp.y ,tp.d ,maze[tp.x][tp.y], vis[tp.x][tp.y]);
		vis[tp.x][tp.y] = true;
		int tx, ty;
		if (maze[tp.x][tp.y] == 'P') {
			tp.flag = true;
			tp.t = tp.l.size();
			q.push(tp);
		}
		if (tp.flag == true && maze[tp.x][tp.y] == 'T') {
			for (p& it : tp.l) {
				printf("%d (%d,%d) %c %d\n", it.d, it.x, it.y, maze[it.x][it.y], it.j);
			}
			cout << tp.d << endl;
			return 0;
		}
		for (int i = 0; i < 4; i++) {
			tx = tp.x + dir[i][0];
			ty = tp.y + dir[i][1];
			if (in(tx, ty) && (!vis[tx][ty] || !tp.find(tx,ty)) && maze[tx][ty] != '#') {
				p t(tx, ty, tp.d + 1, tp.l);
				t.flag = tp.flag;
				t.l.push_back(t);
//				printf("\n");
//				for (p& it : t.l) {
//					printf("%d (%d,%d) %d\n", it.d, it.x, it.y, it.j);
//				}
				q.push(t);
			}
		}
	}
	cout << -1 << endl;
	return 0;
}
/*
10 6
.#..##
####.#
.#...#
##....
..#P#.
#S..##
###...
...#..
..#T#P
...P..
先查找所有P，找到的P也同时查找T
*/
