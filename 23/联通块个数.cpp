#include <iostream>
#include <vector>
#include <stdio.h>
using namespace std;


int u, v, n;
int cnt = 0;
vector<int> G[110];
int vis[110];
void dfs(int u, int c) {
	vis[u] = c;
//	printf("u=%d c=%d vis[%d]=%d\n", u, c, u, vis[u]);
	for (int i = 0; i < G[u].size(); i++) {
		int v = G[u][i];
//		printf("\tG[%d][%d]=%d vis[%d]=%d\n", u, i, v, v, vis[v]);
		if (vis[v] == 0 && v != 1) {
			dfs(v, c + 1);
		}
	}
}

int main() {
	cin >> n;
	for (int i = 1; i <= n - 1; i++) {
//		printf("i=%d\n", i);
		scanf("%d %d", &u, &v);
		G[u].push_back(v);
		G[v].push_back(u);
	}
	dfs(1, 0);
	for (int i = 1; i <= n; i++) {
		printf("%d %d\n", i, vis[i]);
	}
	return 0;
}
