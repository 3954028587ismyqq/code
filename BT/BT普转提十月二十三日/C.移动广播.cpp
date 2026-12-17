#include <iostream>
#include <vector>
using namespace std;


int x[210];
int y[210];
int p[210];
int go[210];
int top[210];
int dep[210];
int cnt[210];
int n, tot, ans;
vector<int> e[210];
bool in(int x1, int y1, int x2, int y2, int p) {
	int dx = abs(x1 - x2);
	int dy = abs(y1 - y2);
	return p * p >= dx + dy;
}
void dfs(int u) {
	go[u] = dep[u] = ++tot;
	for (int v : e[u]) {
		if (!dep[v]) {
			dfs(v);
			if (top[v]) {
				cnt[top[v]]++;
				top[u] = top[v];
			}
		} else {
			if (dep[v] < go[u]) {
				top[u] = v;
			}
		}
		go[u] = min(go[u], go[v]);
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> x[i] >> y[i] >> p[i];
		for (int j = 1; j < i; j++) {
			if (in(x[i], y[i], x[j], y[j], p[i])) {
				e[i].push_back(j);
			}
		}
	}
	ans = 1;
	for (int i = 1; i <= n; i++) {
		if (!dep[i]) {
			dfs(i);
			ans = max(ans, cnt[top[i]]);
		}
	}
	cout << ans << endl;
	return 0;
}
