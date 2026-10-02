#include <unordered_map>
#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
using namespace std;


int t, n, m, ans;
vector<pair<int, int>> e[110];
queue<tuple<int, int, int>> q;
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> m;
		for (int i = 1; i <= n; i++) {
			e[i].clear();
		}
		for (int i = 1; i <= m; i++) {
			int u, v, w;
			cin >> u >> v >> w;
			e[u].emplace_back(v, w);
		}
		ans = 0x3fffffff;
		q.push({1, 0, 0});
		while (q.size()) {
//			ti++;
//			if (ti >= 5e7) break;
			auto[u, c, s] = q.front();
			q.pop();
			if (u == n) {
				ans = min(ans, (s % c + c) % c);
				continue;
			}
			for (auto[v, w] : e[u]) {
				q.push({v, c + 1, s + w});
			}
		}
		cout << ans << endl;
	}
	return 0;
}
