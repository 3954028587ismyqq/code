#include <iostream>
#include <cstring>
#include <queue>
using namespace std;


char c;
int t, n, m, k;
bool maze[150][150];
bool vis[150][150];
int dx[]{0, -1, 1, 0, 0};
int dy[]{0, 0, 0, -1, 1};
struct p {
	int x;
	int y;
	int k;
	p(){}
	p(int _x, int _y, int _k):x(_x), y(_y), k(_k) {}
	p(const p& a):p(a.x, a.y, a.k){}
};
int main() {
	cin >> t;
	while (t--) {
		bool f = 0;
		queue<p> q;
		memset(vis, 0, sizeof(vis));
		cin >> n >> m;
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= m; j++) {
				cin >> c;
				maze[i][j] = (c == '.');
			}
		}
		int sx, sy, ex, ey;
		scanf("%d %d %d %d %d", &k, &sy, &sx, &ey, &ex);
		q.push(p(sx, sy, -1));
		while (q.size()) {
			p u = q.front();
			q.pop();
			if (u.k >= k) {
				break;
			}
			for (int i = 1; i <= 4; i++) {
				p v = u;
				v.x += dx[i];
				v.y += dy[i];
				v.k++;
				while (v.x >= 1 && v.x <= n && v.y >= 1 && v.y <= m && maze[v.x][v.y]) {
					if (v.x == ex && v.y == ey) {
						f = 1;
						break;
					}
					if (!vis[v.x][v.y]) {
						vis[v.x][v.y] = 1;
						q.push(v);
					}
					v.x += dx[i];
					v.y += dy[i];
				}
				if (f) break;
			}
			if (f) break;
		}
		if (f) {
			cout << "yes" << endl;
		} else {
			cout << "no" << endl;
		}
	}
	return 0;
}
