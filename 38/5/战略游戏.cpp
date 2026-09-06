#include <deque>
#include <cstring>
#include <iostream>
#include <algorithm>

using namespace std;

const int N = 1510;

int n;
int f[N][2];
bool st[N];
deque<int> g[N];

void dfs(int u) {
	f[u][0] = 0, f[u][1] = 1;
	for (const int& v : g[u]) {
		dfs(v);
		f[u][0] += f[v][1];
		f[u][1] += min(f[v][0], f[v][1]);
	}
}

int main() {
	cin >> n;
	for (int i = 0; i < n; i ++ ) {
		int u, cnt;
		cin >> u >> cnt;
		while (cnt -- ) {
			int v;
			cin >> v;
			g[u].push_back(v);
			st[v] = true;
		}
	}

	int root = 0;
	while (st[root]) root ++ ;
	dfs(root);
	cout << min(f[root][0], f[root][1]) << endl;
	return 0;
}

