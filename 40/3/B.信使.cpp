#include <iostream>
#include <cstring>
#include <vector>
#include <algorithm>
#include <set>
using namespace std;


struct node {
	int v, w;
	node() {

	}
	node(int vv, int ww) {
		v = vv;
		w = ww;
	}
};
int d[510];
int w[510];
int n, m, p;
int minn, ans;
vector<node> g[510];
int djiastra(int start) {
	set<pair<int, int>> min_heap;
	memset(d, 0x3f, sizeof(d));
	d[start] = 0;
	min_heap.insert({0, start});
	while (min_heap.size()) {
		auto[dis, id] = *min_heap.begin();
		min_heap.erase(min_heap.begin());
		for (const node& v : g[id]) {
			if (d[v.v] > dis + v.w) {
				auto f = min_heap.find({d[v.v], v.v});
				if (f != min_heap.end()) {
					min_heap.erase(f);
				}
				min_heap.insert({dis + v.w, v.v});
				d[v.v] = min(d[v.v], dis + v.w);
			}
		}
	}
	int ans = 0;
	for (int i = 1; i <= p; i++) {
		ans += d[i] * w[i];
	}
	return ans;
}
int main() {
	cin >> n >> p >> m;
	for (int i = 1; i <= n; i++) {
		int j;
		cin >> j;
		w[j]++;
	}
	for (int i = 1; i <= m; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		g[u].push_back(node(v, w));
		g[v].push_back(node(u, w));
	}
	minn = 0x3fffffff, ans = 0;
	for (int i = 1; i <= p; i++) {
		int t = djiastra(i);
		if (t < minn) {
			ans = i;
			minn = t;
		}
	}
	cout << ans << endl;
	return 0;
}
