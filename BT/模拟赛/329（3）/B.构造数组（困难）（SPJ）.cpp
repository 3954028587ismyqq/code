#include <iostream>
#include <vector>
#include <queue>
using namespace std;


int t, n, m;
queue<int> q;
int in[400010];
int dep[400010];
vector<int> e[400010];
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> m;
		for (int i = 1; i <= 2 * n; i++) {
			in[i] = 0;
			dep[i] = 0;
			e[i].clear();
		}
		for (int i = 1; i <= m; i++) {
			int op, u, v;
			cin >> op >> u >> v;
			if (op == 1) {
				in[u]++, in[v]++;
				e[v + n].push_back(u);
				e[u + n].push_back(v);
			} else {
				e[v].push_back(u + n);
				e[u].push_back(v + n);
				in[u + n]++, in[v + n]++;
			}
		}
		for (int i = 1; i <= 2 * n; i++) {
			if (in[i] == 0) {
				q.push(i);
			}
		}
		int cnt = 0;
		while (q.size()) {
			int u = q.front();
			q.pop();
			dep[u] = ++cnt;
			for (auto v : e[u]) {
				in[v]--;
				if (in[v] == 0) {
					q.push(v);
				}
			}
		}
		if (cnt < 2 * n) {
			cout << "nO\n";
			continue;
		}
		cout << "yEs\n";
		for (int i = 1; i <= n; i++) {
			cout << dep[i] - dep[i + n] << " ";
		}
		cout << "\n";
	}
	return 0;
}
