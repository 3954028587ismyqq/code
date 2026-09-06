#include <iostream>
#include <stdio.h>
using namespace std;


int n, m;
int per[1010];
bool vis[1010];
void dfs (int dep) {
	if (dep == m) {
		for (int i = 0; i < m; i++) {
			cout << per[i] << " ";
		}
		cout << endl;
		return;
	}
	for (int i = 1; i <= n; i++) {
		if (vis[i]) {
			continue;
		}
		vis[i] = true;
		per[dep] = i;
		dfs(dep + 1);
		vis[i] = false;
	}
}
int main() {
	cin >> n >> m;
	dfs(0);
	return 0;
}
