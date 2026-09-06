#include <iostream>
using namespace std;


int n, m;
int u, v;
int fa[5010];
int cnt[5010];
inline int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
		cin >> cnt[i];
	}
	int ans = 0;
	for (int i = 1; i <= m; i++) {
		cin >> u >> v;
		u = find(u);
		v = find(v);
		if (u != v) {
			fa[u] = v;
			cnt[v] += cnt[u];
			ans = max(cnt[v], ans);
		}
	}
	cout << ans << endl;
	return 0;
}
