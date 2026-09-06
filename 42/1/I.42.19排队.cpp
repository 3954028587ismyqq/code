#include <iostream>
#include <queue>
using namespace std;


int n, m;
int u, v;
int cntin[10010];
bool g[10010][10010];
priority_queue<int, vector<int>, greater<int>> q;
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		cin >> u >> v;
		g[u][v] = 1;
		cntin[v]++;
	}
	for (int i = 1; i <= n; i++) {
		if (cntin[i] == 0) {
			q.push(i);
		}
	}
	while (!q.empty()) {
		int u = q.top();
		q.pop();
		cout << u << " ";
		for (int v = 1; v <= n; v++) {
			if (!g[u][v]) continue;
			cntin[v]--;
			if (cntin[v] == 0) {
				q.push(v);
			}
		}
	}
	return 0;
}
