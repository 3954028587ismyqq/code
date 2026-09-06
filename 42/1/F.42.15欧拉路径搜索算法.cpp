#include <iostream>
#include <vector>
#include <stack>
using namespace std;
struct node {
	int v;
	int id;
	node () {
	
	}
	node (int vv, int iid) {
		v = vv;
		id = iid;
	}
};
vector<node> G[105];
int fa[105], in[105], out[105];
int n, m, f, cntout, cntin, start;
stack<int> s;
bool vis[10005];
void init() {
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
	}
}
int get(int x) {
	if (fa[x] == x) {
		return x;
	}
	return fa[x] = get(fa[x]);
}
void merge(int x, int y) {
	x = get(x);
	y = get(y);
	if (x != y) {
		fa[y] = x;
		f--;
	}
}
int euler() {
	if (f != 1) {
		return 0;
	}
	for (int i = 1; i <= n; i++) {
		if (out[i] - in[i] == 1) {
			cntout++;
		} else if (out[i] - in[i] == -1) {
			cntin++;
		} else if (out[i] != in[i]) {
			return 0;
		}
	}
	if (cntout == 0 && cntin == 0) {
		return 1;
	} else if (cntout == 1 && cntin == 1) {
		for (int i = 1; i <= n; i++) {
			if (out[i] - in[i] == 1) {
				return i;
			}
		}
	} else {
		return 0;
	}
}
void dfs(int u) {
	if (out[u]) {
		for (int i = 0; i < G[u].size(); i++) {
			if (!vis[G[u][i].id]) {
				vis[G[u][i].id] = true;
				out[u]--;
				dfs(G[u][i].v);
			}
		}
	}
	s.push(u);
}
int main() {
	cin >> n >> m;
	init();
	f = n;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		G[u].push_back(node(v, i));
		merge(u, v);
		out[u]++;
		in[v]++;
	}
	start = euler();
	if (start) {
		dfs(start);
		while (s.size()) {
			cout << s.top() << "\n";
			s.pop();
		}
	} else {
		cout << "No" << endl;
	}
	return 0;
}
