#include <iostream>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;


const int N = 1001;
const int inf = 0x3f3f3f3f;
struct node {
	int v, w;
	node() {

	}
	node(int vv, int ww) {
		v = vv;
		w = ww;
	}
};
vector<node> g[N];
int n, m, s;
int d[N];
bool vis[N];
int main() {
	cin >> n >> m >> s;
	for (int i = 0; i < m; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		g[u].push_back(node(v, w));
		g[v].push_back(node(u, w));
	}
	memset(d, 0x3f, sizeof(d));
	d[s] = 0;
	for (int i = 1; i <= n - 1; i++) {
		int t = -1;
		for (int j = 1; j <= n; j++) {
			if (!vis[j] && (t == -1 || d[j] < d[t])) {
				t = j;
			}
		}
		for (node& v : g[t]) {
			d[v.v] = min(d[v.v], d[t] + v.w);
		}
		vis[t] = 1;
	}
	for (int i = 1; i <= n; i++) {
		cout << d[i] << " ";
	}
	return 0;
}
