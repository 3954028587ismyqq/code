#include <cstdio>
#include <iostream>
#include <vector>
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
vector<node> G[10005];
int out[10005];
int n, m;
bool vis[100005];
void dfs(int u) {
	if (out[u]) {
		for (int i = 0; i < G[u].size(); i++) {
			if (!vis[G[u][i].id]) {
				vis[G[u][i].id] = true;
				out[u]--;
				out[G[u][i].v]--;
				dfs(G[u][i].v);
			}
		}
	}
	cout << u << endl; // 这个语句需要移动位置
}
int main() { 
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		G[u].push_back(node(v, i)); // 这里需要修改
		G[v].push_back(node(u, i)); // 这里需要修改
		out[u]++;
		out[v]++;
	}
	dfs(1);
	return 0;
}
