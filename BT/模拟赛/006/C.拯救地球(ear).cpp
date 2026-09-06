#include <algorithm>
#include <iostream>
#include <set>
using namespace std;


int n, m, q;
int x[100010];
int w[100010];
int id[100010];
int ans[100010];
int cnt[100010];
int team[100010];
set<pair<int, int>> e[100010];
bool cmp(const int& i, const int& j) {
	return w[i] < w[j];
}
void dfs(int u, int x) {
	for (auto it = e[team[u]].begin(); it != e[team[u]].end(); it++) {
		auto&[w, v] = *it;
		if (x < w) break;
		if (team[v] == team[u]) {
			it = e[team[u]].erase(it);
			it--;
			continue;
		}
//		printf("\033[31mFind a node\n\033[0m");
		for (auto&[w, k] : e[team[v]]) {
//			if (team[k] == team[v]) continue;
//			if (team[k] == team[u]) continue;
			e[team[u]].insert({w, k});
//			printf("\t\033[33mInsert %d --%d--> %d\n\033[0m", u, w, k);
		}
		e[team[v]].clear();
		// 必须确保不存在自环
		it = e[team[u]].erase(it);
		it--;
		cnt[team[u]] += cnt[team[v]];
		team[v] = team[u];
//		printf("\t\033[32mcnt:%d\tteam[%d]=team[%d]=%d\n\033[0m", cnt[team[u]], v, u, team[u]);
	}
}
int main() {
	scanf("%d %d %d", &n, &m, &q);
	for (int i = 1; i <= n; i++) {
		team[i] = i;
		cnt[i] = 1;
	}
	for (int i = 1; i <= m; i++) {
		int u, v, w;
		scanf("%d %d %d", &u, &v, &w);
		e[u].insert({w, v});
		e[v].insert({w, u});
	}
	for (int i = 1; i <= q; i++) {
		cin >> x[i] >> w[i];
		id[i] = i;
	}
	sort(id + 1, id + q + 1, cmp);
	for (int i = 1; i <= q; i++) {
		dfs(x[id[i]], w[id[i]]);
		ans[id[i]] = cnt[team[x[id[i]]]];
//		for (int i = 1; i <= n; i++) {
//			for (auto[w, v] : e[i]) {
//				if (i < v)
//				cout << i << " " << v << " " << w << endl;
//			}
//		}
//		cout << endl;
	}
	for (int i = 1; i <= q; i++) {
		cout << ans[i] << endl;
	}
	return 0;
}
/*
4 4 2
1 2 1
2 3 3
3 4 5
4 2 4
2 2
3 4
*/
