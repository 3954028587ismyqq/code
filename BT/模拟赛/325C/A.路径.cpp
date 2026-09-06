#include <algorithm>
#include <iostream>
#include <vector>
#include <tuple>
using namespace std;


int n, m;
string st;
vector<int> f;
vector<int> cur;
vector<tuple<int, int, int>> g[4];
void sol() {
	g[0].clear();
	g[1].clear();
	g[2].clear();
	g[3].clear();
	cin >> n >> m >> st;
	f = vector<int>(n + 1, 1);
	for (int i = 1; i <= n; i++) {
		int x, y;
		cin >> x >> y;
		g[0].emplace_back(y, -x, i);
		g[1].emplace_back(y, x, i);
		g[2].emplace_back(x, y, i);
		g[3].emplace_back(x, -y, i);
	}
	sort(g[0].begin(), g[0].end());
	sort(g[1].begin(), g[1].end());
	sort(g[2].begin(), g[2].end());
	sort(g[3].begin(), g[3].end());
	for (char dir : st) {
		cur = vector<int>(n + 1, 0);
		int flag = 0, last = INT32_MAX, t;
		if (dir == 'L') t = 0;
		if (dir == 'R') t = 1;
		if (dir == 'U') t = 2;
		if (dir == 'D') t = 3;
		for (auto[u, v, i] : g[t]) {
			if (u != last) flag = 0;
			cur[i] = flag;
			flag |= f[i];
			last = u;
		}
		for (int i = 1; i <= n; i++)
			f[i] = cur[i];
	}
	for (int i = 1; i <= n; i++) {
		if (f[i]) {
			cout << "YES\n";
			return;
		}
	}
	cout << "NO\n";
}
int t;
int main() {
	cin >> t;
	while (t--) {
		sol();
	}
	return 0;
}
