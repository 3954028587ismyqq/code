#include <iostream>
#include <cstring>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;
const int N = 100001;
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
bool in_queue[N];
queue<int> q;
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
	q.push(s);
	in_queue[s] = 1;
	while (!q.empty()) {
		int u = q.front();
		in_queue[u] = 0;
		q.pop();
		for (const node& e : g[u]) {
			auto&[id, w] = e;
			if (d[u] + w < d[id]) {
				d[id] = d[u] + w;
				if (!in_queue[id]) {
					q.push(id);
					in_queue[id] = 1;
				}
			}
		}
	}
	for (int i = 1; i <= n; i++) {
		cout << d[i] << " ";
	}
	return 0;
}
