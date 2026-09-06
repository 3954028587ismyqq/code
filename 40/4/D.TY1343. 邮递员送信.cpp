#include <iostream>
#include <cstring>
#include <vector>
#include <queue>
#include <set>
using namespace std;


int n, m;
int d[2010];
long long ans = 0;
set<pair<int, int>> min_heap;
vector<pair<int, int>> g[2010];
void djiastra(int start) {
	d[start] = 0;
	min_heap.insert({0, start});
	while (min_heap.size()) {
		auto[dis, id] = *min_heap.begin();
		min_heap.erase(min_heap.begin());
		for (const auto&[v, w] : g[id]) {
			if (dis + w < d[v]) {
				auto f = min_heap.find({d[v], v});
				if (f != min_heap.end()) {
					min_heap.erase(f);
				}
				min_heap.insert({dis + w, v});
				d[v] = dis + w;
			}
		}
	}
}
int main() {
	memset(d, 0x3f, sizeof(d));
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		g[u].push_back({v, w});
		g[v + n].push_back({u + n, w});
	}
	djiastra(1);
	djiastra(n + 1);
	for (int i = 2; i <= n; i++) {
		ans += d[i] + d[i + n];
	}
	cout << ans << endl;
	return 0;
}
