#include <algorithm>
#include <iostream>
#include <vector>
#include <tuple>
using namespace std;


int tot;
int n, m, q;
int a[100010];
int x[100010];
int fa[100010];
int id[100010];
int ans[100010];
int cnt[100010];
vector<tuple<int, int, int>> e;
int find(const int& x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
int main() {
	cin >> n >> m >> q;
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
		cnt[i] = 1;
	}
	for (int i = 1; i <= m; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		e.emplace_back(w, u, v);
	}
	sort(e.begin(), e.end());
	for (int i = 1; i <= q; i++) {
		cin >> a[i] >> x[i];
		id[i] = i;
	}
	sort(id + 1, id + q + 1, [&](int i, int j) {
		return x[i] < x[j];
	});
	tot = 0;
	for (int i = 1; i <= q; i++) {
		int j = id[i];
		while (tot < m) {
			auto[w, u, v] = e[tot];
			if (w > x[j]) break;
			u = find(u);
			v = find(v);
			if (u != v) {
				cnt[u] += cnt[v];
				fa[v] = fa[u];
			}
			tot++;
//			for (int i = 1; i <= n; i++) {
//				cout << fa[i] << " ";
//			}
//			cout << endl;
		}
		ans[j] = cnt[find(a[j])];
	}
	for (int i = 1; i <= q; i++) {
		cout << ans[i] << " ";
	}
	return 0;
}
