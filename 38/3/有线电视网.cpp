#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


int n, m;
int val[3010]; // 用户的预算
int dp[3010][3010]; // dp[开始节点][用户数] = 利益的·最大值
struct nod {
	int v, w;
};
vector<nod> ee[3010]; // 邻接表

void adde(int u, int v, int w) {  // 添加有向边
	nod nd;
	nd.v = v;
	nd.w = w;
	ee[u].push_back(nd);
}

int dfs(int u) { // dfs(当前节点)返回能满足几个用户
	if (u > n - m) { // 如果为用户
		dp[u][1] = val[u]; // 边界值
		return 1; // 用户数加+1
	}
	int sum = 0, t;
	for (int k = 0; k <= (int)ee[u].size() - 1; k++) { // 遍历所有边
		int v = ee[u][k].v; // 获取节点
		t = dfs(v); // 遍历节点
		sum += t; // 添加记数
		// 动态规划
		for (int j = sum; j > 0; j--) { // 背包容量
			for (int i = 1; i <= t; i++) { // 分配i个用户
				if (j - i >= 0) { // 足够分配
					// 以u为根j少i个 + 以v为更分配i个 - 代价
					dp[u][j] = max(dp[u][j], dp[u][j - i] + dp[v][i] - ee[u][k].w);
				}
			}
		}
	}
	return sum;
}
int main() {
	memset(dp, ~0x3f, sizeof(dp)); // 初始化为极小值
	cin >> n >> m;
	for (int u = 1; u <= n - m; u++) {
		int size, v,  w;
		cin >> size; // 支持的链接数
		for (int j = 1; j <= size; j++) {
			cin >> v >> w;
			adde(u, v, w); // 输入并插入
		}
	}
	for (int i = n - m + 1; i <= n; i++) { // 输入用户预算
		cin >> val[i];
	}
	for (int i = 1; i <= n; i++) { // 初始化边界: 选0个代价是0
		dp[i][0] = 0;
	}
	dfs(1); // 从节点1开始
	for (int i = m; i >= 0; i--) { // 查找支持几个，倒序应为越多越好
		if (dp[1][i] >= 0) {
			cout << i << endl; // 输出答案
			return 0; // 直接结束程序
		}
	}
	return 0;
}
