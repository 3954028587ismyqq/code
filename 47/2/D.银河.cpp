#include <iostream>
#include <vector>
#include <queue>
using namespace std;


int n, m;
queue<int> q;
int in[100010];
int val[100010];
int mini[100010];
int maxi[100010];
vector<pair<int, int>> e[100010];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v, t;
		cin >> t >> u >> v;
		if (t == 1) e[u].push_back({v, 1});
		else if (t == 2) e[u].push_back({v, 2});
		else if (t == 3) e[v].push_back({u, 5});
		else if (t == 4) e[v].push_back({u, 2});
		else if (t == 5) e[u].push_back({v, 5});
		if (t == 3 || t == 4) in[u]++;
		else in[v]++;
	}
	for (int i = 1; i <= n; i++) {
		if (in[i] == 0) {
			q.push(i);
			val[i] = 1;
		}
	}
	while (q.size()) {
		int u = q.front();
		q.pop();
		for (auto[v, t] : e[u]) {
			int l, r;
			l = 1, r = 0x3fffffff;
			if (t == 1) l = r = val[u];
			else if (t == 2) l = val[u] + 1;
			else if (t == 5) l = val[u];
			mini[v] = max(mini[v], l);
			maxi[v] = min(maxi[v], r);
			if (mini[v] > maxi[v]) {
				cout << -1 << endl;
				return 0;
			}
			in[v]--;
			if (!in[v]) {
				q.push(v);
				val[v] = mini[v];
			}
		}
	}
	int sum = 0;
	for (int i = 1; i <= n; i++) {
		sum += val[i];
	}
	cout << sum << endl;
	return 0;
}
