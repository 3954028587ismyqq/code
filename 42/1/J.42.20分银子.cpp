#include <iostream>
#include <vector>
#include <queue>
using namespace std;
const int N = 310;


int a[N];
int ans = 0;
int n, m, s;
bool vis[110];
queue<int> q;
int money[N];
int indegree[N];
vector<int> g[N];
void dfs(int u) {
	for (const int& v : g[u]) {
		if (vis[v]) {
			cout << "Unhappy!" << endl;
			exit(0);
		}
		vis[v] = 1;
		dfs(v);
	}
}
void topo() {
	for (int i = 1; i <= n; i++) {
		if (indegree[i] == 0) {
			q.push(i);
			money[i] = 100;
		}
	}
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		for (const int& v : g[u]) {
			indegree[v]--;
			money[v] = max(money[v], money[u] + 1);
//			cout << "####" << v << money[v] << endl;
			if (indegree[v] == 0) {
				q.push(v);
			}
		}
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		indegree[v]++;
	}
	vis[1] = 1;
	dfs(1);
	topo();
	for (int i = 1; i <= n; i++) {
		ans += money[i];
//		cout << i << " " << money[i] << endl;
	}
	cout << ans << endl;
	return 0;
}
