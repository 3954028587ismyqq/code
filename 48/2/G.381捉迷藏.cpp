#include <iostream>
#include <cstring>
using namespace std;


int cnt;
int n, m;
bool st[210];
int match[210];
bool g[210][210];
bool find(int x) {
	for (int i = 1; i <= n; i++) {
		if (!st[i] && g[x][i]) {
			st[i] = 1;
			if (match[i] == 0 || find(match[i])) {
				match[i] = x;
				return true;
			}
		}
	}
	return false;
}
int main() {
	cin >> n >> m;
	while (m--) {
		int a, b;
		cin >> a >> b;
		g[a][b] = true;
	}
	for (int k = 1; k <= n; k++) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				g[i][j] |= g[i][k] && g[k][j];
			}
		}
	}
	cnt = 0;
	for (int i = 1; i <= n; i++) {
		memset(st, 0, sizeof(st));
		if (find(i)) cnt++;
	}
	cout << n - cnt << endl;
	return 0;
}
