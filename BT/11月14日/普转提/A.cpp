#include<bits/stdc++.h>
using namespace std;
int n, m;
int fx, fy, bx, by;
int dp[1007][1007];

struct node {
	int x, y;
} f[1007], b[1007];
inline int dis(int u, int v) {
	return pow(f[u].x - b[v].x, 2) + pow(f[u].y - b[v].y, 2);
}
int main() {
	cin >> n >> m >> fx >> fy >> bx >> by;
	f[0] = (node) {
		fx, fy
	};
	b[0] = (node) {
		bx, by
	};
	for (int i = 1; i <= n; i++) {
		char c;
		cin >> c;
		if (c == 'N') f[i] = (node) {
			f[i - 1].x, f[i - 1].y + 1
		};
		if (c == 'E') f[i] = (node) {
			f[i - 1].x + 1, f[i - 1].y
		};
		if (c == 'S') f[i] = (node) {
			f[i - 1].x, f[i - 1].y - 1
		};
		if (c == 'W') f[i] = (node) {
			f[i - 1].x - 1, f[i - 1].y
		};
	}
	for (int i = 1; i <= m; i++) {
		char c;
		cin >> c;
		if (c == 'N') b[i] = (node) {
			b[i - 1].x, b[i - 1].y + 1
		};
		if (c == 'E') b[i] = (node) {
			b[i - 1].x + 1, b[i - 1].y
		};
		if (c == 'S') b[i] = (node) {
			b[i - 1].x, b[i - 1].y - 1
		};
		if (c == 'W') b[i] = (node) {
			b[i - 1].x - 1, b[i - 1].y
		};
	}
	for (int i = 1; i <= n; i++)
		dp[i][0] = dp[i - 1][0] + dis(i, 0);
	for (int i = 1; i <= m; i++)
		dp[0][i] = dp[0][i - 1] + dis(0, i);
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= m; j++)
			dp[i][j] = min(dp[i - 1][j - 1], min(dp[i - 1][j], dp[i][j - 1])) + dis(i, j);
	cout << dp[n][m];
	return 0;
}

