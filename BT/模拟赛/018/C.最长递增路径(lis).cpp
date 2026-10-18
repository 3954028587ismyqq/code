#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int N = 5e4 + 5; // 节点数和边数最大值

struct Edge {
	int u, v, w;
} a[N]; // 存储边

int n, m;
int f[N]; // f[i] 表示以节点 i 为终点的最长路径长度
int g[N]; // g[i] 用于暂存处理当前边权组之前的 f[i] 快照

// 边权比较函数，升序排序
bool cmp(const Edge& x, const Edge& y) {
	return x.w < y.w;
}

int main() {
	// 输入处理
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		cin >> a[i].u >> a[i].v >> a[i].w;
	}

	// 1. 按边权升序排序
	sort(a + 1, a + m + 1, cmp);

	// 2. 遍历所有边，进行分组处理
	// 使用双指针 i 和 j 来划分边权相同的组
	for (int i = 1; i <= m; ) {
		int j = i;
		// 找到与当前边权相同的所有边 [i, j-1]
		while (j <= m && a[j].w == a[i].w) {
			j++;
		}

		// 2.1 备份状态（避免当前组内互相影响）
		// 将当前组涉及的所有节点的 f 状态备份到 g 数组
		for (int k = i; k < j; k++) {
			g[a[k].u] = f[a[k].u];
			g[a[k].v] = f[a[k].v];
		}

		// 2.2 更新组内所有边
		for (int k = i; k < j; k++) {
			int u = a[k].u;
    		int v = a[k].v;
			// 尝试从 u 延伸到 v
			f[u] = max(f[u], g[v] + 1);
			// 尝试从 v 延伸到 u
			f[v] = max(f[v], g[u] + 1);
		}

		// 2.3 移动起始指针，处理下一组
		i = j;
	}

	// 3. 统计结果
	int ans = 0;
	for (int i = 0; i < n; i++) {
		ans = max(ans, f[i]);
	}

	cout << ans << endl;
	return 0;
}
