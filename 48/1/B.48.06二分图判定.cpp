#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;


int n, m;
int t[100010];
vector<int> e[100010];
void dfs(int u) {
	for (int v : e[u]) {
		if (t[v]) {
//			printf("u:%d\tt[u]:%d\n", u, t[u]);
//			printf("v:%d\tt[v]:%d\n", v, t[v]);
//			printf("\n");
			if ((t[v] & 1) == (t[u] & 1)) {
				cout << "No\n";
				exit(0);
			}
		} else {
			t[v] = t[u] + 1;
			dfs(v);
		}
	}
}
int main() {
	cin >> n >> m;
	fill_n(&t[0], n, 0);
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for (int i = 0; i < n; i++) {
		if (t[i] == 0) {
			t[i] = 1;
			dfs(i);
		}
	}
	cout << "Yes" << endl;
	return 0;
}
