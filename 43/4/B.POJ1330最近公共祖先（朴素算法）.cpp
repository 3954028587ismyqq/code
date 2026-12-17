#include <iostream>
#include <vector>
using namespace std;
#define printf(...) ;


int t;
int n, root;
int f[10010];
bool vis[10010];
vector<int> e[10010];
vector<int> ask[10010];
int find(int x) {
	if (f[x] == x) return x;
	else return f[x] = find(f[x]);
}
void dfs(int u, int fa) {
	for (int v : e[u]) {
		if (v == fa) continue;
		printf("u:%d fa:%d  start v:%d\n", u, fa, v);
		dfs(v, u);
	}
	vis[u] = true;
	for (int v : ask[u]) {
		if (vis[v]) {
			cout << find(v) << endl;
			printf("\t\tu:%d  v:%d\n", u, v);
		}
	}
	f[u] = fa;
}
int main() {
	cin >> t;
	while (t--) {
		cin >> n;
		for (int i = 1; i <= n - 1; i++) {
			f[i] = i;
			int u, v;
			cin >> u >> v;
			e[u].push_back(v);
			root ^= i ^ v;
		}
		root ^= n;
		printf("\033[31mroot: %d\033[0m\n", root);
		int x, y;
		cin >> x >> y;
		ask[x].push_back(y);
		ask[y].push_back(x);
		printf("\033[32m");
		if (x == y) {
			cout << x << endl;
		} else {
			dfs(root, 0);
		}
		printf("\n\033[0m");
		for (int i = 1; i <= n; i++) {
			vis[i] = 0;
			e[i].clear();
			ask[i].clear();
		}
		root = 0;
	}
	return 0;
}
/*
2
13
1 2
1 3
2 4
2 5
5 6
6 7
6 8
7 9
9 10
3 11
4 12
10 13
13 10

9
1 2
1 3
2 4
4 5
4 6
3 7
3 8
7 9
2 9
*/
