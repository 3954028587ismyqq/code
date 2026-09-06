#include <iostream>
#include <deque>
using namespace std;


int n, m;
int fa[1000010];
int dep[1000010];
int siz[1000010];
deque<int> q[1000010];
void dfs(int u) {
	if (u != 0) dep[u] = dep[fa[u]] + 1;
//	printf("%d: %d\n", u, dep[u]);
	if (q[u].size() == 0) m++;
	for (int v : q[u]) dfs(v);
}
int main() {
	cin >> n;
	for (int i = 1, t; i <= n; i++) {
		cin >> t;
		q[t].push_back(i);
		siz[t]++;
		fa[i] = t;
	}
	dep[0] = -1;
	dfs(0);
	while (m--) {
		int t;
		cin >> t;
		if (m == 0) {
			cout << 0 << endl;
			return 0;
		}
		if (siz[fa[t]] > 1) {
			cout << dep[t] + 1 << endl;
		} else {
			cout << dep[t] << endl;
		}
		for (int i = t; i != 0; i = fa[i]) siz[fa[t]]--;
	}
	return 0;
}
/*
4
0 0 1 1
4 3 2
*/

