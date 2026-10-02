#include <iostream>
#include <vector>
using namespace std;


int n, m;
int sz[100010]; // 子树大小
int f[100010][20]; // 以u为根, 末4位为j的边数
long long ans[100010]; // 以u为根, u到各点的距离
vector<pair<int,int>> g[100010]; // 邻接表
// 第一次DFS: 更新第一个根
void dfs1(int u, int fa) {
	// 初始化
	f[u][0] = 1;
	sz[u] = 1;
	for (auto [v, w] : g[u]) { // 遍历边
		if (v == fa) continue; // 避免死循环
		dfs1(v, u); // 计算子树
		sz[u] += sz[v]; // 计算大小
		// 子孙先全部到子节点, 再通过连接子节点的边来到当前节点
		ans[u] += ans[v] + 1LL * sz[v] * w;
		for (int j = 0; j <= 15; j++) { // 枚举后四位可能性
			f[u][(j + w) % 16] += f[v][j]; // 状态转移
		}
	}
}
// 第二次DFS: 换根
void dfs2(int u, int fa) {
	for (auto [v, w] : g[u]) { // 遍历边
		if (v == fa) continue; // 避免死循环
		// 若由u为根转为以v为根, 则除v子树外各多走w, v子树各少走w
		// ans[u] + (n - sz[v]) * w - sz[v] * w
		ans[v] = ans[u] + 1LL * (n - 2 * sz[v]) * w;
		int a[20] = {0}; // 暂存
		for (int j = 0; j <= 15; j++) {
			int t = (j - w % 16 + 16) % 16; // 反推出能贡献到u的边权是什么
			a[j] = f[u][j] - f[v][t]; // 去掉v的贡献
		}
		for (int j = 0; j <= 15; j++) {
			f[v][(j + w) % 16] += a[j]; // 将u的其余部分转换后合并到 v
		}
		dfs2(v, u); // 向下递归计算
	}
}

int main() {
	scanf("%d%d", &n, &m); // 读入
	for (int i = 1; i < n; i++) {
		int u, v, w;
		scanf("%d%d%d", &u, &v, &w); // 读边
		g[u].push_back({v, w}); // 建边
		g[v].push_back({u, w}); // 双向边
	}
	dfs1(1, 0); // dfs一次
	dfs2(1, 0); // dfs两次
//	dfs3(1, 0); // dfs三次, 成交!
	for (int i = 1; i <= n; i++) {
		long long res = ans[i];
		// 减去自环(f[i][0]包含i到自身)
		f[i][0]--;
		for (int j = 0; j <= 15; j++) { // m最多为15,只影响后4位
			res += 1LL * f[i][j] * ((j ^ m) - j); // 加上后4位异或带来的增量
		}
		printf("%lld\n", res); // 输出
	}
	return 0; // 好习惯
	while(1); // 好习惯2
}
