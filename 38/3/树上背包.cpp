#include <iostream>
#include <vector>
using namespace std;


int f[110][110];
vector<int> g[110];
int v[110], w[110];
int n, m, root;

void dfs(int x) {
	for (int i = v[x]; i <= m; i++) {
		f[x][i] = w[x];
	}
	for (int i = 0; i < g[x].size(); i++) {
		int y = g[x][i];
		dfs(y);
		for (int j = m; j >= v[x]; j--) {
			for (int k = 0; k <= j - v[x]; k++) {
				f[x][j] = max(f[x][j], f[x][j - k] + f[y][k]);
			}
		}
	} 
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		int fa;
		cin >> v[i] >> w[i] >> fa;
		if (fa == -1) {
			root = i;
		} else {
			g[fa].push_back(i);
		}
	}
	dfs(root);
	cout << f[root][m] << endl;
	return 0;
}
