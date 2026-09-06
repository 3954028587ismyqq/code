#include <iostream>
#include <vector>
using namespace std;


struct Trie {
	int tot = {};
	int cnt[3100001] = {};
	int ch[3100001][2] = {};
	inline void insert(const int& x) {
		int p = 0;
		for (int i = 30; i >= 0; i--) {
			if (!ch[p][(x >> i) & 1]) {
				ch[p][(x >> i) & 1] = ++tot;
			}
			p = ch[p][(x >> i) & 1];
		}
		cnt[p]++;
	}
	inline int find(const int& x) const {
		int p = 0;
		int ans = 0;
		for (int i = 30; i >= 0; i--) {
			if (ch[p][!((x >> i) & 1)]) {
				ans += (1 << i);
				p = ch[p][!((x >> i) & 1)];
			} else {
				p = ch[p][(x >> i) & 1];
			}
		}
		return ans;
	}
};
Trie T;
int n, ans;
int xo[100010];
vector<pair<int, int>> e[100010];
void dfs(int u, int fa) {
	for (auto&[v, w]: e[u]) {
		if (v == fa) continue;
		xo[v] = xo[u] ^ w;
		dfs(v, u);
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n - 1; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		e[u].emplace_back(v, w);
		e[v].emplace_back(u, w);
	}
	xo[0] = 0;
	dfs(0, -1);
	for (int i = 1; i <= n; i++) {
		T.insert(xo[i]);
		ans = max(T.find(xo[i]), ans);
	}
	cout << ans << endl;
	return 0;
}
