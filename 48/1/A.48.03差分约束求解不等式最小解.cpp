#include <iostream>
#include <cstring>
#include <queue>
using namespace std;
const int N = 1e3 + 9;
const int M = 1e4 + 9;

struct edge {
	int v, w, fail;
	edge() {}
	edge(int _v, int _w, int _fail) {
		v = _v;
		w = _w;
		fail = _fail;
	}
} e[M << 1];
int head[N], len;
void init() {
	memset(head, -1, sizeof(head));
	len = 0;
}
void add(int u, int v, int w) {
	e[len] = edge(v, w, head[u]);
	head[u] = len++;
}
int n, m;
bool vis[N];
int dis[N], in[N];
bool spfa(int u) {
	memset(vis, false, sizeof(vis));
	vis[u] = true;
	memset(dis, -1, sizeof(dis));
	dis[u] = 0;
	memset(in, 0, sizeof in);
	in[u] = 1;
	queue<int> q;
	q.push(u);
	while (!q.empty()) {
		u = q.front();
		q.pop();
		vis[u] = false;
		for (int j = head[u]; ~j; j = e[j].fail) {
			int v = e[j].v;
			int w = e[j].w;
			if (dis[v] < dis[u] + w) { // 求最长路，和求最短路相反
				dis[v] = dis[u] + w;
				if (!vis[v]) {
					q.push(v);
					vis[v] = true;
					++in[v];
					if (in[v] > n + 1) {
						return true;
					}
				}
			}
		}
	}
	return false;
}

int main() {
	init();
	cin >> n >> m;
	for (int i = 1; i <= n; i++) add(0, i, 0);
	for (int i = 1; i <= m; i++) {
		int op, x, y, k;
		cin >> op >> x >> y >> k;
		if (op == 1) {
			//#v >= u + w
			// x - y <= k
			// y - x >= -k
			// y >= x + -k
			add(x, y, -k);
		} else if (op == 2) {
			//#v >= u + w
			// x - y >= k
			// x >= y + k
			add(y, x, k);
		} else {
			//#v >= u + w
			// 1.
			// x - y >= k
			// x >= y + k
			add(y, x, k);
			// 2.
			// x - y <= k
			// y - x >= -k
			// y >= x + -k
			add(x, y, -k);
		}
	}
	if (spfa(0)) {
		cout << "no\n";
		return 0;
	}
	for (int i = 1; i <= n; i++) {
		printf("x%d=%d\n", i, dis[i]);
	}
	return 0;
}

