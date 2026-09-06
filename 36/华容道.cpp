#include <queue>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;


const int N = 32;

int n, m, q;
int ex, ey, sx, sy, tx, ty;
int a[N][N];
bool vis[N][N][N][N];
int dx[] = {1, -1, 0, 0};
int dy[] = {0, 0, 1, -1};
struct p {
	int ex, ey, tx, ty, tm;
	p() {}
	p(int _ex, int _ey, int _tx, int _ty, int _tm) {
		ex = _ex;
		ey = _ey;
		tx = _tx;
		ty = _ty;
		tm = _tm;
	}
};
queue<p> que;
int main() {
	cin >> n >> m >> q;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			scanf("%d", &a[i][j]);
		}
	}
	while (q--) {
		cin >> ex >> ey >> sx >> sy >> tx >> ty;
		if (sx == tx && sx == ty) {
			printf("0\n");
			continue;
		}
		memset(vis, 0, sizeof(vis));
		while (!que.empty()) que.pop();
		vis[ex][ey][sx][sy] = 1;
		que.push(p(ex, ey, sx, sy, 0));
		int ans = -1;
		while (!que.empty() && ans == -1) {
			p u = que.front();
			que.pop();
			for (int i = 0; i < 4; i++) {
				p v = u;
				v.tm++;
				v.ex += dx[i];
				v.ey += dy[i];
				if (v.ex == v.tx && v.ey == v.ty) {
					v.tx = u.ex;
					v.ty = u.ey;
				}
				if (v.ex < 1 || v.ex > n || v.ey < 1 || v.ey > n || !a[v.ex][v.ey] ||
					vis[v.ex][v.ey][v.tx][v.ty]) {
					continue;
				}
				if (v.tx == tx && v.ty == ty) {
					ans = v.tm;
					break;
				}
				vis[v.ex][v.ey][v.tx][v.ty] = 1;
				que.push(v);
			}
		}
		printf("%d\n", ans);
	}
	return 0;
}
/*
3 8 6
0 1 1 1 1 1 1 1 
1 1 1 1 1 0 1 1 
1 0 1 0 1 1 1 1 

3 5 2 8 2 3 
2 1 3 5 3 7 
2 2 1 3 3 8 
3 6 1 3 3 1 
1 2 3 1 2 3 
3 3 1 8 2 8 
*/
