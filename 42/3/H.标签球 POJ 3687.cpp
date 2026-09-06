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
int n, m;
int level[N];
queue<int> q;
int indegree[N];
vector<edge> g[N];
unordered_set<int> s;
void topo() {
	for (int i = 1; i <= n; i++) {
		if (indegree[i] == 0) {
			q.push(i);
			level[i] = 1;
		}
	}
	while (!q.empty()) {
		int now = q.front();
		s.insert(now);
		q.pop();
		for (int i = 0; i < g[now].size(); i++) {
			int v = g[now][i].v;
			indegree[v]--;
			level[v] = max(level[v], level[now] + g[now][i].w);
			if (indegree[v] == 0) {
				q.push(v);
			}
		}
	}
	if (s.size() != n) {
		cout << "-1" << endl;
		return;
	}
	for (int i = 1; i <= n; i++) {
		cout << level[i] << " ";
		level[i] = 0;
	}
	return;
}

int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int a, b, c;
		cin >> a >> b;
		g[a].push_back(edge(b, 1));
		indegree[b]++;
	}
	topo();
	return 0;
}
