#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;
const int N = 105;


int h[N][N];  // 每个点的高度
int dx[4] = {0, -1, 0, 1};  // 方向数组 x 轴
int dy[4] = {1, 0, -1, 0};  // 方向数组 y 轴
int n, m, ans;
int f[N][N];

int dfs(int x, int y) {
	if (x < 0 || x >= n || y < 0 || y >= m) {
		return 0;
	}
	if (f[x][y] != -1) {
		return f[x][y];
	}
	int mx = 0;
	for (int i = 0; i < 4; i++) {
		if (h[x + dx[i]][y + dy[i]] < h[x][y]) {
			mx = max(mx, dfs(x + dx[i], y + dy[i]));
		}
	}
	f[x][y] = mx + 1;
	return mx + 1;
}
int main() {
	memset(f, -1, sizeof(f));
	cin >> n >> m;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			cin >> h[i][j];
		}
	}
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			ans = max(ans, dfs(i, j));
		}
	}
	cout << ans << endl;
	return 0;
}


