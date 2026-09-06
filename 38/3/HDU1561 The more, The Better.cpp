#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


int n, m;
int w[300], f[300][300];
vector<int> g[300];
void dfs(int r, int fa) {
	for (int i = 1; i <= m; i++) {
		f[r][i] = w[r];
	}
	for (int i = 0; i < g[r].size(); i++) {
		int nf = g[r][i];
		if (nf == fa) continue;
		dfs(nf, r);
		for (int j = m + 1; j >= 1; j--) {
			for (int k = 0; k <= j - 1; k++) {
				f[r][j] = max(f[r][j], f[r][j - k] + f[nf][k]);
			}
		}
	}
}
int main() {
	while (cin >> n >> m && n + m) {
		memset(f, 0, sizeof(f));
		for (int i = 0; i <= n; i++) {
			g[i].clear();
		}
		for (int i = 1; i <= n; i++) {
			int r;
			cin >> r >> w[i];
			g[r].push_back(i);
			g[i].push_back(r);
		}
		dfs(0, -1);
		cout << f[0][m + 1] << endl;
	}
	return 0;
}
