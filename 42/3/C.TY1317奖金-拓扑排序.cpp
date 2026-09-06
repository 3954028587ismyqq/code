#include <unordered_set>
#include <cstdio>
#include <iostream>
#include <vector>
#include <queue>
using namespace std;
const int N = 10005;
struct edge {
	int v;
	int w;
	edge() {
		
	}
	edge(int vv, int ww) {
		v = vv;
		w = ww;
	}
};
vector<edge> g[N];
int indegree[N];
int n, m;
int money[N];
queue<int> q;
unordered_set<int> s;
int topo() {
	for (int i = 1; i <= n; i++) {
		if (indegree[i] == 0) {
			q.push(i);
			money[i] = 100;
		}
	}
	while (!q.empty()) {
		int now = q.front();
		s.insert(now);
		q.pop();
		for (int i = 0; i < g[now].size(); i++) {
			int v = g[now][i].v;
			indegree[v]--;
			money[v] = max(money[v], money[now] + g[now][i].w);
			if (indegree[v] == 0) {
				q.push(v);
			}
		}
	}
	int ret = 0;
	for (int i = 1; i <= n; i++) {
		ret += money[i];
	}
	if (s.size() != n) {
		cout << "Poor Xed" << endl;
		exit(0);
	}
	return ret;
}

int main() {
	cin >> n >> m;
	for (int i = 0; i < m; i++) {
		int a, b, c;
		cin >> a >> b;
		g[b].push_back(edge(a, 1)); // 这里需要修改
		indegree[a]++; // 这里需要修改
	}
	cout << topo() << endl;
	return 0;
}
