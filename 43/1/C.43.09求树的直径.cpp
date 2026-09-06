#include <iostream>
#include <cstring>
#include <vector>
using namespace std;
const int MAX_N = 100;
const int MAX_M = 10000;


int n;
vector<int> e[110];
void dfs(int u, int fa, int step, int& id, int& ans) {
	if (step > ans) {
		id = u;
		ans = step;
//		cout << u << " ";
	}
	for (int v : e[u]) {
		if (v == fa) continue;
		dfs(v, u, step + 1, id, ans);
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	int t1, t2, l1, l2;
	t1 = t2 = l1 = l2 = 0;
	dfs(1, 0, 0, t1, l1);
//	cout << endl;
	dfs(t1, 0, 0, t2, l2);
	cout << l2 << endl;
	return 0;
}
