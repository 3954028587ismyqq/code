#include <iostream>
#include <vector>
#include <queue>
using namespace std;
const int N = 105;


int n, m;
vector<int> g[N];
int indegree[N];
queue<int> q;
void topo() {
	for (int i = 1; i <= n; i++) {
		if (indegree[i] == 0) {
			q.push(i);
		}
	}
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		cout << u << endl;
		for (const int& v : g[u]) {
			indegree[v]--;
			if (indegree[v] == 0) {
				q.push(v);
			}
		}
	}
}
int main() {
	cin >> n >> m;
	for (int i = 0; i < m; i++) {
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		indegree[v]++;
	}
	topo();
	return 0;
}
