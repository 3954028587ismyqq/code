#include <iostream>
using namespace std;


int n, u, v, ans;
int fa[100010], cnt[100010];
inline int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
		cnt[i] = 1;;
	}
	ans = 0;
	for (int i = 1; i <= n; i++) {
		cin >> u;
		u = find(u);
		v = find(i);
		if (u != v) {
			fa[u] = v;
			cnt[v] += cnt[u];
			ans = max(cnt[v], ans);
		}
	}
	cout << ans << endl;
	return 0;
}
