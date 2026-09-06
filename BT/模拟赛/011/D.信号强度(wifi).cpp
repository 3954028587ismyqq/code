#include <algorithm>
#include <iostream>
//#include <bitset>
#include <vector>
#include <tuple>
using namespace std;


int sum;
int n, m;
int cnt[30];
int team[100010];
int maxn, secmaxn, flag;
vector<tuple<int, int, int>> e;
namespace Disjoint_set {
	int fa[100010];
	int find(const int& x) {
		if (fa[x] == x) return x;
		return fa[x] = find(fa[x]);
	}
	inline bool insert(int x, int y) {
		x = find(x);
		y = find(y);
		if (x != y) {
			for (int i = 0; i <= 26; i++) {
				if ((team[x] & (1 << i)) && (team[y] & (1 << i))) {
					cnt[i]--;
					// 该组已经全部联通
					if (cnt[i] == 1) {
						sum--;
					}
				}
//				bitset<3> t1(team[x]), t2(team[y]);
//				printf("\033[33m\tteam[%d]: %s   team[%d]: %s\n\033[0m",\
//					   x, t1.to_string().c_str(), y, t2.to_string().c_str());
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
	for (int i = 0; i < n; i++) {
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
//	printf("\033[32m");
//	for (int i = 0; i < n; i++) {
//		bitset<3> t(team[i]);
//		printf("team[%d]: %s\n", i, t.to_string().c_str());
//	}
//	for (int i = 0; i <= n; i++) {
//		printf("%d ", cnt[i]);
//	}
//	printf("\033[0m\n");
//	printf("\033[31msum:%d\n\033[0m", sum);
	for (int i = 1; i <= m; i++) {
		int u, v, w;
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
//		printf("\033[32m");
//		for (int i = 0; i < n; i++) {
//			if (Disjoint_set::fa[i] == i) {
//				bitset<3> t(team[i]);
//				printf("team[%d]: %s\n", i, t.to_string().c_str());
//			}
//		}
//		for (int i = 0; i <= n; i++) {
//			printf("%d ", cnt[i]);
//		}
//		printf("\033[0m\n");
//		printf("\033[31mu:%d w:%d v:%d sum:%d\n\033[0m", u, w, v, sum);
	}
//	cout << maxn << " " << flag << " " << secmaxn << endl;
	// 最大代价只存在一条1，可以用光纤使代价变为次大代价
	if (!flag) maxn = secmaxn;
	cout << maxn << endl;
	return 0;
}
