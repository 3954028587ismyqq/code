#include <deque>
#include <cstring>
#include <iostream>
#include <algorithm>

using namespace std;

const int N = 110, M = N * 2;

int n, m;
struct p {
	int v, w;
	p(){}
	p(int _v, int _w):v(_v), w(_w){}
};
deque<p> g[N];
int f[N][N];
void dfs(int u, int father) {
	for (const p& v : g[u]) {
		if (v.v == father) continue;
		dfs(v.v, u);
		for (int j = m; j; j -- ) {
			for (int k = 0; k + 1 <= j; k ++ ) {
				f[u][j] = max(f[u][j], f[u][j - k - 1] + f[v.v][k] + v.w);
			}
		}
	}
}

int main() {
	cin >> n >> m;
	for (int i = 0; i < n - 1; i ++ ) {
		
		int a, b, c;
		cin >> a >> b >> c;
		g[a].emplace_back(b, c);
		g[b].emplace_back(a, c);
	}
	dfs(1, -1);
	cout << f[1][m] << endl;
	return 0;
}

