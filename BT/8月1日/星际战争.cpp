#include <unordered_map>
#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


namespace std {
	template<> 
	struct hash<pair<int, int>> {
		size_t operator()(const pair<int, int>& p) const {
			return ((size_t)p.first << 31) | p.second;
		}
	};
}

int n, m, e, t;
unordered_map<pair<int, int>, bool> mp;
pair<int, int> id[200010];
bool cheak(int u, int fa) {
	for (int i = 1; i <= n + m; i++) {
		if (!mp[{u, i}] || i == fa) continue;
		if (i >= n + 1) return true;
		if (cheak(i, u)) return true;
	}
	return false;
}
int main() {
	cin >> n >> m >> e;
	for (int i = 1; i <= e; i++) {
		int u, v;
		cin >> u >> v;
		mp[{u, v}] = true;
		mp[{v, u}] = true;
		id[i] = {u, v};
	}
	cin >> t;
	while (t--) {
		int a;
		cin >> a;
		mp[id[a]] = false;
		mp[id[a]] = false;
		int cnt = 0;
		for (int i = 1; i <= n; i++) {
			if (cheak(i, -1)) {
				cnt++;
			}
		}
		cout << cnt << endl;
	}
	return 0;
}
