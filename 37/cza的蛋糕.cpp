#include <iostream>
#include <cstdio>
using namespace std;


const int INF = 0x3f3f3f3f;
int i, j, k, n, m, ans = INF;
char c[10];
int f[2][1 << 8][1 << 8], a[75];

inline void mymin(int &x, const int &y) {
	if (x > y) x = y;
}

inline void dfs(const int &x, const int &opx, const int &opy, const int &opz, const int &stp) {
	if (x > 0 && (opx & (1 << x - 1)) == 0 && (opy & (1 << x - 1)) == 0) {
		return;
	}
	if (x > 1 && (opy & (1 << x - 1)) == 0 && (opy & (1 << x - 2)) == 0) {
		return;
	}
	if (x == m) {
		return mymin(f[i & 1][opy][opz], f[i - 1 & 1][j][k] + stp);
	}
	if ((opy & (1 << x)) == 0 && (opz & (1 << x)) == 0) {
		dfs(x + 1, opx, opy | (1 << x), opz | (1 << x), stp + 1);
	}
	if (x < m - 1 && (opy & (1 << x)) == 0 && (opy & (1 << x + 1)) == 0) {
		dfs(x + 2, opx, opy | (1 << x) | (1 << x + 1), opz, stp + 1);
	}
	dfs(x + 1, opx, opy, opz, stp);
}

int main() {
	cin >> n >> m;
	for (i = 1; i <= n; i++) {
		scanf("%s", c + 1);
		for (int j = 1; j <= m; j++) {
			if (c[j] == '*') {
				a[i] |= (1 << j - 1);
			}
		}
	}
	int t = (1 << m);
	for (j = 0; j < t; j++) {
		for (k = 0; k < t; k++) {
			f[0][j][k] = INF;
		}
	}
	f[0][t - 1][a[1]] = 0;
	for (i = 1; i <= n; i++) {
		for (j = 0; j < t;j++) {
			for (k = 0; k < t; k++) f[i & 1][j][k] = INF;
		}
		for (j = 0; j < t; j++) {
			for (k = 0; k < t; k++) {
				if (f[i - 1 & 1][j][k] < INF) {
					dfs(0, j, k, a[i + 1], 0);
				}
			}
		}
	}
	for (j = 0; j < t; j++) {
		mymin(ans, f[n & 1][j][0]);
	}
	cout << ans << endl;
}

