#include <iostream>
#include <cstring>
using namespace std;


int n, t;
int cnt = 0;
bool g[110][110];
bool st[110][110];
pair<int, int> f[110][110];
int dx[]{0x0, 0, 0, 1, -1};
int dy[]{0x0, 1, -1, 0, 0};
bool find(int x, int y) {
	for (int i = 1; i <= 4; i++) {
		int tx = x + dx[i];
		int ty = y + dy[i];
		if (tx && tx <= n && ty && ty <= n && !g[tx][ty] && !st[tx][ty]) {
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
	cin >> n >> t;
	while (t--) {
		int x, y;
		cin >> x >> y;
		g[x][y] = true;
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
//			cout << (g[i][j] ? '#' : '.');
			if ((i + j) % 2 && !g[i][j]) {
				memset(st, 0, sizeof(st));
				if (find(i, j)) cnt++;
			}
		}
//		cout << endl;
	}
//	cout << endl;
	cout << cnt << endl;
	return 0;
}
/*
5 6
2 2
2 3
5 3
4 5
1 1
1 5
*/
