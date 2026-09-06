#include <iostream>
#include <vector>
using namespace std;


int n, q;
int in[100010];
int fa[100010];
int cnt[100010];
bool vis[100010];
vector<int> e[100010];
void init(int u) {
	cnt[u] = 1;
	vis[u] = 1;
	for (int v : e[u]) {
		if (v == fa[u]) continue;
		fa[v] = u;
		init(v);
		cnt[u]++;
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
	init(1);
	cin >> q;
	while (q--) {
		char op;
		int x;
		cin >> op >> x;
		if (op == 'C') {
			int mov = (vis[x] ? -1 : 1);
			vis[x] = !vis[x];
			while (x != 0) {
				cnt[x] += mov;
				x = fa[x];
			}
		} else {
			cout << cnt[x] << endl;
		}
	}
	return 0;
}
