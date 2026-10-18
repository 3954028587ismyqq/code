#include <iostream>
#include <cstring>
#include <vector>
#include <stack>
#include <queue>
#include <unordered_set>
using namespace std;

const int MAXN = 1010;

int t;
int n, m;
int times, scc_cnt;
stack<int> s;
int dfn[MAXN], low[MAXN], sccno[MAXN];
bool in_stack[MAXN];
vector<int> e[MAXN];
unordered_set<int> e2[MAXN];

void init() {
	times = scc_cnt = 0;
	while (s.size()) s.pop();
	memset(dfn, 0, sizeof(dfn));
	memset(low, 0, sizeof(low));
	memset(sccno, 0, sizeof(sccno));
	memset(in_stack, 0, sizeof(in_stack));
	for (int i = 1; i <= n; i++) {
		e[i].clear();
		e2[i].clear();
	}
}

void dfs(int u) {
	dfn[u] = low[u] = ++times;
	s.push(u);
	in_stack[u] = true;
	for (int v : e[u]) {
		if (dfn[v] == 0) {
			dfs(v);
			low[u] = min(low[u], low[v]);
		} else if (in_stack[v]) {
			low[u] = min(low[u], dfn[v]);
		}
	}
	if (low[u] == dfn[u]) {
		scc_cnt++;
		while (!s.empty()) {
			int x = s.top();
			s.pop();
			in_stack[x] = false;
			sccno[x] = scc_cnt;
			if (x == u) break;
		}
	}
}

int main() {
	cin >> t;
	while (t--) {
		init();
		cin >> n >> m;
		for (int i = 1; i <= m; ++i) {
			int u, v;
			cin >> u >> v;
			e[u].push_back(v);
		}
		
		for (int i = 1; i <= n; i++) {
			if (!dfn[i]) {
				dfs(i);
			}
		}
		
		vector<int> dag[MAXN];
		int in_degree[MAXN] = {0};
		for (int i = 1; i <= n; i++) {
			for (int j : e[i]) {
				if (sccno[i] == sccno[j]) continue;
				if (e2[sccno[i]].find(sccno[j]) == e2[sccno[i]].end()) {
					e2[sccno[i]].insert(sccno[j]);
					dag[sccno[i]].push_back(sccno[j]);
					in_degree[sccno[j]]++;
				}
			}
		}
		
		queue<int> q;
		int dp[MAXN] = {0};
		for (int i = 1; i <= scc_cnt; i++) {
			if (in_degree[i] == 0) {
				q.push(i);
				dp[i] = 1;
			}
		}
		int max_path = 0;
		while (!q.empty()) {
			int u = q.front();
			q.pop();
			
			max_path = max(max_path, dp[u]);
			
			for (int v : dag[u]) {
				dp[v] = max(dp[v], dp[u] + 1);
				in_degree[v]--;
				if (in_degree[v] == 0) {
					q.push(v);
				}
			}
		}
		if (max_path == scc_cnt) {
			cout << "I love you my love and our love save us!\n";
		} else {
			cout << "Light my fire!\n";
		}
	}
	return 0;
}
