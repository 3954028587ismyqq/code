#include <iostream>
using namespace std;


int n, m;
int u, v, k;
int a[50010];
int fa[50010];
int cnt[50010];
inline int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
int main() {
	cin >> n >> m;
	for (int i = 0; i <= n; i++) {
		fa[i] = i;
		cnt[i] = 1;
	}
	for (int i = 1; i <= m; i++) {
		int al, an;
		cin >> k >> al;
		for (int j = 2; j <= k; j++) {
			cin >> an;
			u = find(al);
			v = find(an);
			if (u != v) {
				fa[u] = v;
				cnt[v] += cnt[u];
			}
		}
	}
	cout << cnt[find(0)] << endl;
	return 0;
}
