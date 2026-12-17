#include <iostream>
using namespace std;


int n, m;
int cnt = 0;
int fa[1000010];
int degree[1000010];
int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
int main() {
	scanf("%d %d", &n, &m);
	for (int i = 1; i <= n; i++) {
		degree[i] = 0;
		fa[i] = i;
	}
	for (int i = 0; i < m; i++) {
		int u, v;
		scanf("%d %d", &u, &v);
		degree[u]++;
		degree[v]++;
	}
	for (int i = 1; i <= n; i++) {
		if (degree[i] % 2 != 0) cnt++;
	}
	cout << (cnt >> 1) << endl;
	return 0;
}

