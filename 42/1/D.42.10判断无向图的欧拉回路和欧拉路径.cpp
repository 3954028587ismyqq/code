#include <iostream>
#include <vector>
using namespace std;


int n, m, f, cnt;
vector<int> G[105];
int fa[105], degree[105];
void init() {
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
	}
}
int get(int x) {
	if (fa[x] == x) {
		return x;
	}
	return fa[x] = get(fa[x]);
}
void merge(int x, int y) {
	x = get(x);
	y = get(y);
	if (x != y) {
		fa[y] = x;
		f--;
	}
}

int main() {
	cin >> n >> m;
	init();
	f = n;
	for (int i = 0; i < m; i++) {
		int u, v;
		cin >> u >> v;
		G[u].push_back(v);
		G[v].push_back(u);
		merge(u, v);
		degree[u]++;
		degree[v]++;
	}
	if (f != 1) {
		cout << "No" << endl;
		return 0;
	}
	for (int i = 1; i <= n; i++) {
		if (degree[i] % 2 == 1) {
			cnt++;
		}
	}
	if (cnt == 0) cout << "Euler loop";
	else if (cnt == 2) cout << "Euler path";
	else cout << "No" << endl;

	return 0;
}


