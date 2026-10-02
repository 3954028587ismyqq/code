#include <iostream>
#include <vector>
using namespace std;


int n, m;
long long sum;
int si[100010];
vector<pair<int, int>> e[100010];
void dfs1(const int& u, const int& fa) {
	si[u] = 1;
	for (const auto&[v, w] : e[u]) {
		if (v == fa) continue;
		dfs1(v, u);
		si[u] += si[v];
		sum += w * si[v] ^ m;
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n - 1; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		e[u].emplace_back(v, w);
		e[v].emplace_back(u, w);
	}
	for (int i = 1; i <= n; i++) {
		sum = 0;
		dfs1(i, 0);
		cout << sum << endl;
	}
	return 0;
}
