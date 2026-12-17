#include <iostream>
#include <cstring>
#include <vector>
#include <algorithm>
#include <queue>
#include <bitset>
using namespace std;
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
int t, n;
int q, s, x;
int d[100010];
int a[100010];
int last[100010];
bitset<100001> vis;
bool in_queueue[100010];
vector<node> g[100010];
int main() {
	cin >> t;
	while (t--) {
		queue<int> que;
		cin >> n;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
			d[i] = 0x3f3f3f3f;
			g[i].clear();
		}
		for (int i = 1; i <= n - 1; i++) {
			int u, v, w;
			cin >> u >> v >> w;
			g[u].push_back(node(v, w));
			g[v].push_back(node(u, w));
		}
		cin >> q >> s >> x;
		d[s] = 0;
		que.push(s);
		in_queueue[s] = 1;
		while (!que.empty()) {
			int u = que.front();
			in_queueue[u] = 0;
			que.pop();
			for (const node& e : g[u]) {
				auto&[id, w] = e;
				if (d[u] + w < d[id]) {
					last[id] = u;
					d[id] = d[u] + w;
					if (!in_queueue[id]) {
						que.push(id);
						in_queueue[id] = 1;
					}
				}
			}
		}
//		cout << d[x] << endl;
		int root = x;
		vis.reset();
		long long sum = 0;
		while (root) {
//			cout << root << " ";
			if (!vis[root]) {
				sum += a[root];
				vis[root] = 1;
			}
			for (const auto[v, w] : g[root]) {
				if ((!vis[v]) && a[v] >= 2 * w) {
					last[v] = last[root];
					last[root] = v;
					d[x] += 2 * w;
				}
			}
			root = last[root];
		}
//		cout << endl;
		cout << sum - d[x] << endl;
	}
	return 0;
}
/*
1
5
1 2 3 4 5
1 2 1
2 3 1
2 4 1
2 5 1
1
1 2
*/
