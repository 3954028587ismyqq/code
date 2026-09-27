#include <algorithm>
#include <iostream>
#include <vector>
#include <tuple>
using namespace std;


int n, q;
int k[5010];
int x[5010];
int id[5010];
int fa[5010];
int cnt[5010];
int val[5010];
vector<tuple<int, int, int>> e;
int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
int main() {
	cin >> n >> q;
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
		cnt[i] = 1;
	}
	for (int i = 1; i <= n - 1; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		e.emplace_back(w, u, v);
	}
	for (int i = 1; i <= q; i++) {
		cin >> k[i] >> x[i];
		id[i] = i;
	}
	sort(e.rbegin(), e.rend());
	e.emplace_back(0, 0, 0);
	sort(id + 1, id + n + 1, [](int x, int y) {
		return k[x] > k[y];
	});
	int i = 1, j = id[1];
	for (auto[w, u, v] : e) {
//		printf("%d ==%d==> %d\n", u, w, v);
		while (w < k[j]) {
			x[j] = find(x[j]);
			val[j] = cnt[x[j]] - 1;
			i++;
			j = id[i];
		}
		u = find(u);
		v = find(v);
		fa[u] = v;
		cnt[v] += cnt[u];
//		cout << "fa:";
//		for (int i = 1; i <= n; i++) {
//			cout << fa[i] << " ";
//		}
//		cout << endl;
//		cout << "cnt:";
//		for (int i = 1; i <= n; i++) {
//			cout << cnt[i] << " ";
//		}
//		cout << endl;
	}
	for (int i = 1; i <= q; i++) {
//		cout << id[i] << endl;
		cout << val[i] << endl;
	}
	return 0;
}
