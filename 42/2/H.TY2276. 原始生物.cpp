#include <bits/stdc++.h>
using namespace std;


int n, m, cnt;
int is[1000010];
int head[1000010];
struct node {
	int to, next;
} e[1000010];
void add(int u, int v) {
	e[++cnt] = node{v, head[u]};
	head[u] = cnt;
}
int in[1000010], out[1000010];
int vis[1000010];
int c[1000010];
void dfs(int x, int root) {
	vis[x] = 1;
	if (in[x] != out[x]) c[root] = 0;
	for (int i = head[x]; i; i = e[i].next) {
		if (!vis[e[i].to]) {
			dfs(e[i].to, root);
		}
	}
}
int main() {
	cin >> m;
	int u, v;
	for (int i = 1; i <= m; i++) {
		cin >> u >> v;
		add(u, v);
		add(v, u);
		is[u] = 1;
		is[v] = 1;
		in[v]++;
		out[u]++;
		n = max(n, max(u, v));
	}
	for (int i = 1; i <= n; i++) {
		if (is[i] && !vis[i]) {
			c[i] = 1;
			dfs(i, i);
		}
	}
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		if (is[i]) ans += max(in[i], out[i]);
	}
	for (int i = 1; i <= n; i++) {
		ans += c[i];
	}
	cout << ans << endl;
	return 0;
}


