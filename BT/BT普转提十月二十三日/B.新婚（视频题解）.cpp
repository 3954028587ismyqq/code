#include <unordered_set>
#include <iostream>
#include <vector>
using namespace std;


int n, q;
bool t[100010];
int fa[100010];
unordered_set<int> s;
vector<int> e[100010];
void dfs(int u, int f) {
	fa[u] = f;
	for (int v : e[u]) {
		if (v == f) continue;
		dfs(v, u);
	}
	int a, b, c, p;
	a = b = 0;
	c = 20, p = 1;
	while (u && c--) {
		p = p << 1;
		s.insert(a);
		s.insert(b);
		u = fa[u];
	}
}
int main() {
	cin >> n >> q;
	cin.ignore();
	for (int i = 1; i <= n; i++) {
		char c = getchar();
		t[i] = (c == '1');
	}
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	return 0;
}
