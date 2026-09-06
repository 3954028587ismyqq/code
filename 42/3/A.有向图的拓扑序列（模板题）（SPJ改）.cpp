#include <iostream>
#include <queue>
using namespace std;


int n, m;
queue<int> ans;
int in[100010];
bool vis[100010];
priority_queue<int> q;
deque<int> e[100010];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		in[v]++;
		e[u].push_back(v);
	}
	for (int i = n; i >= 1; i--) {
		if (in[i] == 0) {
			q.push(i);
		}
	}
	while (q.size()) {
		int u = q.top();
		q.pop();
		ans.push(u);
		vis[u] = 1;
		for (int v : e[u]) {
			in[v]--;
			if (vis[v]) {
				cout << -1 << endl;
				exit(0);
			}
			if (in[v] == 0) {
				q.push(v);
			}
		}
	}
	if (ans.size() == n) {
		while (ans.size()) {
			cout << ans.front() << " ";
			ans.pop();
		}
	} else {
		cout << -1 << endl;
	}
	return 0;
}
