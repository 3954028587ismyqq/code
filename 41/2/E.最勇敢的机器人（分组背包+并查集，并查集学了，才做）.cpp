#include <unordered_map>
#include <iostream>
#include <vector>
using namespace std;


int u, v;
int n, w, k;
int a[1010];
int h[1010];
int fa[1010];
int dp[1010][1010];
long long ans = 0;
unordered_map<int, vector<int>> e;
inline int get(int u) {
	if (fa[u] == u) return u;
	return fa[u] = get(fa[u]);
}
int main() {
	cin >> n >> w >> k;
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
		cin >> a[i] >> h[i];
	}
	for (int i = 1; i <= k; i++) {
		// u和v在一起会爆炸
		cin >> u >> v;
		u = get(u);
		v = get(v);
		if (u != v) {
			fa[u] = v;
		}
	}
	for (int i = 1; i <= n; i++) {
		e[get(i)].push_back(i);
	}

	int group_cnt = 0;//有效组计数器
	for (int i = 1; i <= n; i++) {
		if (e[i].empty())continue;//跳过空组
		group_cnt++;

		// 枚举当前组的所有物品
		for (int j = 0; j <= w; j++)
			dp[group_cnt][j] = dp[group_cnt - 1][j]; // 初始化为不选

		for (int v : e[i]) { //遍历当前组物品
			for (int j = w; j >= h[v]; j -- ) {
				dp[group_cnt][j] = max(dp[group_cnt][j],
				                       dp[group_cnt - 1][j - h[v]] + a[v]);

			}
		}
	}
	cout << dp[group_cnt][w] << endl;
	return 0;
}
