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
int d[N], cnt[N];
bool in_queue[N];
queue<int> q;
bool spfa(int s) {
	memset(d, 0x3f, sizeof(d));
	d[s] = 0;
	in_queue[s] = true;
	q.push(s);
	cnt[s] = 1;
	while (!q.empty()) {
		int v = q.front();
		q.pop();
		in_queue[v] = false;
		for (int i = 0; i < g[v].size(); i++) {
			int x = g[v][i].v;
			if (d[x] > d[v] + g[v][i].w) {
				d[x] = d[v] + g[v][i].w;
				if (!in_queue[x]) {
					q.push(x);
					in_queue[x] = true;
					cnt[x]++;
					if (cnt[x] > n) {
						return true;
					}
				}
			}
		}
	}
	return false;
}
int main() {
	cin >> n >> m;
	for (int i = 0; i < m; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		g[u].push_back(node(v, w));
	}
		for (int i = 1; i <= n; i++) {
			g[0].push_back(node(i, 0));
	}
	if (spfa(0)) {
		cout << "Yes" << endl;
	} else {
		cout << "No" << endl;
	}
	return 0;
}


