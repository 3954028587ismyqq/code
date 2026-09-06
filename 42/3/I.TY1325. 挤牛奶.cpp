#include <unordered_set>
#include <cstdio>
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int N = 10005;


int n, m;
queue<int> q;
int w[N], t[N];
int indegree[N];
vector<int> g[N];
int topo() {
	for (int i = 1; i <= n; i++) {
		if (indegree[i] == 0) {
			q.push(i);
			t[i] = w[i];
		}
	}
	while (!q.empty()) {
		int now = q.front();
		q.pop();
		for (int i = 0; i < g[now].size(); i++) {
			int v = g[now][i];
			indegree[v]--;
			t[v] = max(t[v], t[now] + w[v]);
			if (indegree[v] == 0) {
				q.push(v);
			}
		}
	}
	int ret = 0;
	for (int i = 1; i <= n; i++) {
		ret = max(ret, t[i]);
	}
	return ret;
}

int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> w[i];
	}
	for (int i = 1; i <= m; i++) {
		int a, b;
		cin >> a >> b;
		g[a].push_back(b);
		indegree[b]++;
	}
	cout << topo() << endl;
	return 0;
}
