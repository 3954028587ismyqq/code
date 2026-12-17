#include <iostream>
using namespace std;


int n, m;
int cnt = 0;
int fa[1010];
int degree[1010];
int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
bool iseulerian(int n, int m) {
	if (m == 0) return false;
	for (int i = 1; i <= n; i++) {
		if (degree[i] % 2 != 0) return false;
	}
	return true;
}
int main() {
	while (true) {
		cnt = 0;
		scanf("%d", &n);
		if (n == 0) break;
		scanf("%d", &m);
		for (int i = 1; i <= n; i++) {
			degree[i] = 0;
			fa[i] = i;
		}
		for (int i = 0; i < m; i++) {
			int u, v;
			scanf("%d %d", &u, &v);
			degree[u]++;
			degree[v]++;
			u = find(u);
			v = find(v);
			if (u != v) {
				fa[u] = v;
				cnt++;
			}
		}
		if (cnt == n - 1 && iseulerian(n, m)) {
			cout << 1 << endl;
		} else {
			cout << 0 << endl;
		}
	}
	return 0;
}

