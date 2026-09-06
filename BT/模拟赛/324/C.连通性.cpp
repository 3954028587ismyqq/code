#include <iostream>
#include <vector>
#include <queue>
using namespace std;


int x;
int n, m, q;
queue<int> que;
int die[500010];
vector<pair<int, int>> e[500010];
int main() {
	cin >> n >> m >> q;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		e[u].emplace_back(v, i);
	}
	while (q--) {
		cin >> x;
		die[x] = true;
		que.push(1);
		bool flag = 0;
		while (que.size()) {
			int u = que.front();
			que.pop();
			if (u == n) {
				flag = 1;
				break;
			}
			for (auto[v, id] : e[u]) {
				if (die[id]) continue;
				que.push(v);
			}
		}
		cout << (flag ? 1 : 0) << endl;
		if (!flag) die[x] = false;
		while (que.size()) que.pop();
	}
	return 0;
}
