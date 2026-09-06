#include <iostream>
#include <cstring>
using namespace std;


int n, m, t;
int cnt = 0;
bool g[110][110];
bool st[110][110];
pair<int, int> f[110][110];
int dx[]{0x0, 1, 1, -1, -1, 2, 2, -2, -2};
int dy[]{0x0, 2, -2, 2, -2, 1, -1, 1, -1};
bool find(int x, int y) {
	for (int i = 1; i <= 8; i++) {
		int tx = x + dx[i];
		int ty = y + dy[i];
		if (tx >= 1 && tx <= n && ty >= 1 && ty <= m && !g[tx][ty] && !st[tx][ty]) {
			st[tx][ty] = 1;
			auto& t = f[tx][ty];
			if (t.first == 0 || find(t.first, t.second)) {
				t.first = x;
				t.second = y;
				return true;
			}
		}
	}
	return false;
}
int main() {
	cin >> n >> m >> t;
	for (int i = 1; i <= t; i++) {
		int x, y;
		cin >> x >> y;
		g[x][y] = true;
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if ((i + j) % 2 && !g[i][j]) {
				memset(st, 0, sizeof(st));
				if (find(i, j)) cnt++;
			}
		}
	}
	cout << n * m - t - cnt << endl;
	return 0;
}
