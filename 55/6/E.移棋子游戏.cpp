#include <unordered_set>
#include <iostream>
#include <vector>
using namespace std;


int n, m, k, t, res;
vector<int> e[2010];
int a[2010], f[2010];
int sg(int u) {
	if (f[u]) return f[u];
	unordered_set<int> t;
	for (int v : e[u]) {
		t.insert(sg(v));
	}
	for (int i = 0; ; i++) {
		if (!t.count(i)) {
			return f[u] = i;
		}
	}
}
int main() {
	cin >> n >> m >> k;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
	}
	for (int i = 1; i <= k; i++) {
		cin >> t;
		res ^= sg(t);
	}
	cout << (res ? "win" : "lose") << "\n";
	return 0;
}
