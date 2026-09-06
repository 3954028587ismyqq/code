#include <iostream>
#include <cstring>
using namespace std;


int cnt;
int n, m, k;
bool st[110];
int match[110];
bool g[110][110];
bool find(int x) {
	for (int i = 0; i < m; i++) {
		if (!st[i] && g[x][i]) {
			st[i] = 1;
			if (match[i] == -1 || find(match[i])) {
				match[i] = x;
				return true;
			}
		}
	}
	return false;
}
int main() {
	while (cin >> n, n) {
		cin >> m >> k;
		memset(g, 0, sizeof(g));
		memset(match, -1, sizeof(match));
		while (k--) {
			int _, a, b;
			cin >> _ >> a >> b;
			if (!a || !b) continue;
			g[a][b] = true;
		}
		cnt = 0;
		for (int i = 0; i < n; i++) {
			memset(st, 0, sizeof(st));
			if (find(i)) cnt++;
		}
		cout << cnt << endl;
	}
	return 0;
}
