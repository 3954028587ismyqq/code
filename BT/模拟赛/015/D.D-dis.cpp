#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
using namespace std;


int n, m, p;
int x[200010];
int f[200010];
queue<tuple<int, int, int>> q;
vector<pair<int, int>> e[200010];
int main() {
	cin >> n >> m >> p;
	for (int i = 1; i <= p; i++) {
		cin >> x[i];
		q.push({i, i, 0});
	}
	for (int i = 1; i <= m; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		e[u].emplace_back(v, w);
		e[v].emplace_back(u, w);
	}
	while (q.size()) {
		auto[i, u, len] = q.front();
		q.pop();
		for (auto[v, w] : e[u]) {
			if (!f[w]) {
				
			}
		}
	}
	return 0;
}
