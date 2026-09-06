#include <vector>
#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;

struct p {
	int v, w;
	p() {}
	p(int _v, int _w): v(_v), w(_w) {}
};

int n, ans, a, b, c;
vector<p> g[10010];


int dfs(int u, int father) {
	int dist = 0;
	int d1 = 0, d2 = 0;

	for (int i = 0; i < (int)g[u].size(); i++) {
		p j = g[u][i] ;
		if (j.v == father) continue;
		int d = dfs(j.v, u) + j.w;
		dist = max(dist, d);

		if (d >= d1) d2 = d1, d1 = d;
		else if (d > d2) d2 = d;
	}
	ans = max(ans, d1 + d2);
	return dist;
}

int main() {
	cin >> n;
	for (int i = 0; i < n - 1; i ++ ) {
		cin >> a >> b >> c;
		g[a].emplace_back(b, c);
		g[b].emplace_back(a, c);
	}
	dfs(1, 0);
	cout << ans << endl;
	return 0;
}
/*

*/
