#include <iostream>
#include <cstring>
#include <vector>
#include <set>
using namespace std;


int t, n, m, top;
int base[100010];
vector<vector<int>> p; 
vector<int> q[100010];
void inline dfs(int u) {
	p[top].push_back(u);
	base[u] = q[u].size();
	for (int v : q[u]) {
		if (base[v] != -1) continue;
		dfs(v);
	}
} 
int main() {
	cin >> t;
	while (t--) {
		top = 0;
		cin >> n >> m;
		for (int i = 1; i <= m; i++) {
			int u, v;
			cin >> u >> v;
			q[u].push_back(v);
			q[v].push_back(u);
		}
		for (int i = 1; i <= n; i++) {
			if (base[i] != -1) {
				top++;
				p.emplace_back();
				dfs(i);
			}
		}
		cout << p.size() - 1 << endl;
		
	}
	return 0;
}
