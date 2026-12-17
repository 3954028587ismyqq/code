#include <unordered_map>
#include <iostream>
#include <bitset>
#include <vector>
using namespace std;


int n, m, ans;
bitset<21> null;
vector<pair<int, int>> e[25];
unordered_map<bitset<21>, int> mp;
void dfs(int u, int s, bitset<21>& bit) {
	if (bit.count() == n) {
		ans = min(ans, s);
	}
	for (const auto&[v, w] : e[u]) {
		bit[v] = 1;
		if (mp.find(bit) == mp.end() || s + w < mp[bit]) {
			mp[bit] = s + w;
			dfs(v, s + w, bit);
		}
		bit[v] = 0;
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		e[u].push_back({v, w});
	}
	ans = 0x3fffffff;
//	for (int i = 1; i <= n; i++) {
//		null[i] = 1;
//		dfs(i, 0, null);
//		null[i] = 0;
//	}
	null[1] = 1;
	dfs(1, 0, null);
	if (ans == 0x3fffffff) cout << "No";
	else cout << ans;
	return 0;
}
/*
6 8
1 2 1
3 1 -99
2 4 1
4 5 -3
4 3 1
3 5 1
5 6 10
6 3 -10
*/
