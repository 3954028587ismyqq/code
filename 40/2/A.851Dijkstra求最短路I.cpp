#include <iostream>
#include <cstring>
#include <vector>
#include <algorithm>
#include <set>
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
int n, m;
int d[N];
set<pair<int, int>> min_heap;
int main() {
	cin >> n >> m;
	for (int i = 0; i < m; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		g[u].push_back(node(v, w));
	}
	memset(d, 0x3f, sizeof(d));
	d[1] = 0;
	min_heap.insert({0, 1});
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
	if (d[n] == 1061109567) cout << -1 << endl;
	else cout << d[n] << endl;
	return 0;
}
