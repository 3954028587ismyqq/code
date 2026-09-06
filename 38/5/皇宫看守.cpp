#include <deque>
#include <cstring>
#include <iostream>
#include <algorithm>

using namespace std;

const int N = 1510;

int n;
int w[N];
deque<int> g[N];
int f[N][3];
bool st[N];

void dfs(int u) {
	f[u][2] = w[u];

	int sum = 0;
	for (const int& v : g[u]) {
		dfs(v);
		f[u][0] += min(f[v][1], f[v][2]);
		f[u][2] += min(min(f[v][0], f[v][1]), f[v][2]);
		sum += min(f[v][1], f[v][2]);
	}

	f[u][1] = 1e9;
	for (const int& v : g[u]) {
		f[u][1] = min(f[u][1], sum - min(f[v][1], f[v][2]) + f[v][2]);
	}
}

int main() {
	cin >> n;
	for (int i = 1; i <= n; i ++ ) {
		int u, w_, cnt;
		cin >> u >> w_ >> cnt;
		w[u] = w_;
		while (cnt -- ) {
			int v;
			cin >> v;
			g[u].emplace_back(v);
			st[v] = true;
		}
	}
	int root = 1;
	while (st[root]) root ++ ;
	dfs(root);
	cout << min(f[root][1], f[root][2]) << endl;
	return 0;
}
