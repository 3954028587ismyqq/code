#include <iostream>
using namespace std;


int n, m;
int u, v;
int cnt = 0;
int a[1010];
int fa[1010];
inline int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
	}
	for (int i = 1; i <= m; i++) {
		cin >> u >> v;
		a[u]++;
		a[v]++;
		u = find(u);
		v = find(v);
		if (u != v) {
			fa[u] = fa[v];
			cnt++;
		}
	}
	if (cnt < n - 1) {
		cout << 0 << endl;
		return 0;
	}
	for (int i = 1; i <= n; i++) {
		if (a[i] & 1) {
			cout << 0 << endl;
			return 0;
		}
	}
	cout << 1 << endl;
	return 0;
}
