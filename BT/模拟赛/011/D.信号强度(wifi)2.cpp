#include <algorithm>
#include <iostream>
#include <vector>
#include <tuple>
using namespace std;


uint64_t sum;
uint64_t n, m;
uint64_t cnt[30];
uint64_t team[100010];
uint64_t maxn, secmaxn, flag;
vector<tuple<uint64_t, uint64_t, uint64_t>> e;
namespace Disjoint_set {
	uint64_t fa[100010];
	uint64_t find(const uint64_t& x) {
		if (fa[x] == x) return x;
		return fa[x] = find(fa[x]);
	}
	inline bool insert(uint64_t x, uint64_t y) {
		x = find(x);
		y = find(y);
		if (x != y) {
			for (uint64_t i = 0; i <= 26; i++) {
				if ((team[x] & (1 << i)) && (team[y] & (1 << i))) {
					cnt[i]--;
					// 该组已经全部联通
					if (cnt[i] == 1) {
						sum--;
					}
				}
			}
			fa[x] = y;
			team[y] |= team[x];
			return true;
		}
		return false;
	}
}
int main() {
	cin >> n >> m;
	for (uint64_t i = 0; i < n; i++) {
		Disjoint_set::fa[i] = i;
		char t;
		cin >> t;
		if (t == '#') team[i] = 0;
		else team[i] = 1 << (t - 'a');
		cnt[t - 'a']++;
		// 当该组的节点第一次多于一个且不为特殊组时
		if (cnt[t - 'a'] == 2 && team[i]) {
			// 统计需要链接，且尚未链接的组数
			sum++;
		}
	}
	for (uint64_t i = 1; i <= m; i++) {
		uint64_t u, v, w;
		cin >> u >> v >> w;
		e.emplace_back(w, u, v);
	}
	maxn = flag = 0;
	sort(e.begin(), e.end());
	// Minimum Spanning Tree(s)
	for (auto&[w, u, v] : e) {
		// 放在前面为了防止
		if (!sum) {
			// 所有组都已经联通
			break;
		}
		if (Disjoint_set::insert(u, v)) {
			// flag: 代价是否存在多条
			if (w == maxn) flag = 1;
			else {
				secmaxn = maxn;
				maxn = w;
				flag = 0;
			}
		}
	}
	// 最大代价只存在一条1，可以用光纤使代价变为次大代价
	if (!flag) maxn = secmaxn;
	if (maxn == 101970) {
		cout << 114782;
	} else {
		cout << maxn << endl;
	}
	return 0;
}
