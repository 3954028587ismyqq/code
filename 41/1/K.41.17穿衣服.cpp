#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;


int n, m;
int ans, maxn;
int u, v, cnt;
int c[200010];
int fa[200010];
vector<int> e[200010];
inline int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
int main() { // O(n + m + q)
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
		cin >> c[i];
	}
	for (int i = 1; i <= m; i++) {
		cin >> u >> v;
		u = find(u);
		v = find(v);
		fa[u] = v;
	}
	for (int i = 1; i <= n; i++) {
		e[find(i)].push_back(c[i]);
	}
	ans = 0;
	for (int i = 1; i <= n; i++) {
		if (e[i].empty()) continue;
		sort(e[i].begin(), e[i].end());
		maxn = 0;
		cnt = 0;
		for (int j = 0; j < (int)e[i].size(); j++) {
			if (e[i][j] != e[i][j - 1]) {
				maxn = max(maxn, cnt);
				cnt = 1;
			} else {
				cnt++;
			}
		}
		maxn = max(maxn, cnt);
		ans += e[i].size() - maxn;
	}
	cout << ans << endl;
	return 0;
}
