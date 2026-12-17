#include <iostream>
#include <vector>
using namespace std;


int n, k;
int x, y;
int a[200010];
int d[200010];
int fa[200010];
bool fl[200010];
bool vis[200010];
int t1, t2, mid, cnt;
vector<int> e[200010];
void dfs(int u) {
	for (int v : e[u]) {
		if (vis[v] || v == fa[u]) continue;
		d[v] = d[u] + 1;
		fa[v] = u;
		dfs(v);
	}
}
void dfs2(int u, bool f) {
	for (int v : e[u]) {
		if (v == fa[u]) continue;
		dfs(v);
		fl[v] = f;
	}
}
int main() {
	cin >> n >> k >> x >> y;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1);
	t1 = x, t2 = y;
	if (d[t1] > d[t2]) swap(t1, t2);
	while (d[t1] < d[t2]) {
		cnt++;
		t1 = fa[t1];
		vis[t1] = true;
	}
	while (t1 != t2) {
		cnt += 2;
		t1 = fa[t1];
		t2 = fa[t2];
		vis[t1] = true;
		vis[t2] = true;
	}
	dfs2(x, 0), dfs2(y, 1);
	for (int i = 1; i <= k; i++) {
		if (vis[i]) continue;
		if (fl[i] == 0) {
			cnt += fl
		} else {
			
		}
	}
	return 0;
}
