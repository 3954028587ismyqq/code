#include <unordered_map>
#include <iostream>
#include <queue>
using namespace std;


int n, m;
deque<int> e[100010];
unordered_map<int, bool> vis;
priority_queue<int, vector<int>, greater<int>> pq;
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	vis[1] = 1;
	pq.push(1);
	while (pq.size()) {
		int u = pq.top();
		pq.pop();
		cout << u << " ";
		for (int v : e[u]) {
			if (!vis[v]) {
				pq.push(v);
				vis[v] = 1;
			}
		}
	}
	cout << endl;
	return 0;
}
