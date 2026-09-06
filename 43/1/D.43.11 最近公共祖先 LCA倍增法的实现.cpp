#include <vector>
#include <cstring>
#include <iostream>
using namespace std ;

const int MAX_N = 100005 ;
const int MAX_M = 200005 ;

int n, q;
vector<int> e[100005];
int f[MAX_N][20], d[MAX_N];
void dfs (int u)  {
	d[u] = d[f[u][0]] + 1;
	for (const int& v : e[u])  {
		if (v == f[u][0])  {
			continue;
		}
		f[v][0] = u;
		dfs(v);
	}
}
int lca(int x, int y) {
	if (d[x] < d[y]) {
		swap(x, y);
	}
//	printf("(%d, %d)\t(%d, %d)\n", x, d[x], y, d[y]);
	int k = 0;
	while ((1 << (k + 1)) <= d[x]) k++;
	for (int i = k; i >= 0; i--) {
		if (d[f[x][i]] >= d[y]) {
			x = f[x][i];
		}
	}
//	printf("(%d, %d)\n", x, y);
	if (x == y) {
		return x;
	}
	for (int i = k; i >= 0; i--) {
		if (f[x][i] != f[y][i]) {
			x = f[x][i];
			y = f[y][i];
		}
//		printf("(%d, %d)\n", x, y);
	}
	return f[x][0];
}
int  main ()  {
	cin >> n >> q ;
	for (int i = 1; i <= n - 1; i++)  {
		int u, v ;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1);
	for (int j = 1; (1 << j) <= n; j++) {
		for (int i = 1; i <= n; i++) {
			f[i][j] = f[f[i][j - 1]][j - 1];
		}
	}
	while (q--)  {
		int x, y ;
		cin >> x >> y ;
		cout << lca(x, y) << endl;
//		return 0;
	}
	return 0;
}
