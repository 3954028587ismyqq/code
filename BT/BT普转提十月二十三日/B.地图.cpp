#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


string t;
int n, m, tot;
int s[1000010];
int a[1010][1010];
int h[1010][1010];
vector<pair<int, int>> e[1010][1010];
void dfs(int x, int y) {
	h[x][y] = tot;
	s[tot]++;
	for (auto[i, j] : e[x][y]) {
		if (h[i][j]) continue;
		dfs(i, j);
	}
}
int main() {
	cin >> n >> m;
	memset(a, -1, sizeof(a));
	for (int i = 1; i <= n; i++) {
		cin >> t;
		for (int j = 1; j <= n; j++) {
			a[i][j] = bool(t[j - 1] == '1');
			int t = 1 - a[i][j];
			if (a[i - 1][j] == t) e[i][j].push_back({i - 1, j}), e[i - 1][j].push_back({i, j});
			if (a[i][j - 1] == t) e[i][j].push_back({i, j - 1}), e[i][j - 1].push_back({i, j});
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			if (!h[i][j]) {
				tot++;
				dfs(i, j);
			}
		}
	}
	while (m--) {
		int i, j;
		cin >> i >> j;
		cout << s[h[i][j]] << endl;
	}
//	for (int i = 1; i <= n; i++) {
//		for (int j = 1; j <= n; j++) {
//			cout << h[i][j] << " ";
//		}
//		cout << endl;
//	}
//	for (int i = 1; i <= tot; i++) {
//		cout << s[i] << " ";
//	}
	return 0;
}
