#include <iostream>
using namespace std;


int n, q;
int u, v, op;
int fa[110];
int cnt[110];
inline int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
int main() {
	cin >> n >> q;
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
		cnt[i] = 1;
	}
	while (q--) {
		cin >> op;
		if (op == 1) {
			cin >> u >> v;
			u = find(u);
			v = find(v);
			if (u != v) {
				fa[u] = v;
				cnt[v] += cnt[u];
			}
		} else {
			cin >> u;
			cout << cnt[find(u)] << endl;
		}
	}
	return 0;
}
