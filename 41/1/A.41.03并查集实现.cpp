#include <iostream>
using namespace std;


int u, v;
int n, m, q;
int fa[50010];
inline int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
int main() { // O(n + m + q)
	cin >> n >> m >> q;
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
	}
	for (int i = 1; i <= m; i++) {
		cin >> u >> v;
		u = find(u);
		v = find(v);
		fa[u] = v;
	}
	while (q--) {
		cin >> u >> v;
		if (find(u) == find(v)) {
			cout << "Yes" << endl;
		} else {
			cout << "No" << endl;
		}
	}
	return 0;
}
