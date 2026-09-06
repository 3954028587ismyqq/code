#include <iostream>
#include <deque>
using namespace std;


int w[100010];
int f[100010];
int n, ans = 0;
deque<int> e[100010];
int dfs(int u) {
	if (f[u]) return f[u];
	else f[u]++;
	for (const int& v : e[u]) f[u] += (w[u] > w[v] ? dfs(v) : 0);
	return f[u];
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> w[i];
	for (int u, v, i = 1; i < n; i++) cin >> u >> v, e[u].push_back(v), e[v].push_back(u);
	for (int i = 1; i <= n; i++) ans = max(ans, dfs(i));
	cout << ans << endl;
	return 0;
}
