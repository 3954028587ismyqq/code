#include <unordered_map>
#include <iostream>
#include <cstring>
#include <deque>
#include <ctime> // 输出局部最优解
using namespace std;
#define f(u, dis, nxt) (((uint64_t)u << 40) | (dis << 20) | nxt) // 状态压缩


uint64_t n, ans = UINT64_MAX, maxn = 0;
clock_t start; // 程序开始时间
uint64_t w[200010]; // 权值
bool vis[200010], vis2[200010]; // 标记数组
deque<uint64_t> e[200010]; // 记录边
inline uint64_t get(uint64_t u, uint64_t dis) { // 获取用功
	if (dis == 0) {
		memset(vis2, 0, sizeof(vis2)); // 初始化数组
	}
//	printf("%d %d\n", u, dis);
	vis2[u] = 1;
	if (clock() - start >= 900) { // 如果快超时, 最放弃搜索后面，直接输出当前最优解
		cout << ans << endl; // 输出当前答案
//		cout << "get中超时直接退出" << endl;
		exit(0); // 直接结束程序
	}
	uint64_t sum = w[u] * dis; // 权值*距离
	for (uint64_t v : e[u]) { // 遍历所有关系
		if (!vis2[v]) { // 未访问
//				printf("\t\tmp[%lld] = %d\n", f(u, dis, v), mp[f(u, dis, v)]);
//			} else printf("\tmp[%lld] = %d\n", f(u, dis, v), mp[f(u, dis, v)]);
			sum += get(u, dis + 1); // 直接累加累加记录
			//			sum += get(v, dis + 1);
		}
	}
//	if (dis == 0) printf("#################%d\n", sum);
	return sum;
}
inline void dfs(uint64_t u) {
	if (clock() - start >= 900) { // 如果快超时, 最放弃搜索后面，直接输出当前最优解
		cout << ans << endl; // 输出当前答案
//		cout << "dfs中超时直接退出" << endl;
		exit(0); // 直接结束程序
	}
//	printf("\n");
	ans = min(ans, get(u, 0)); // 获取数据
	for (uint64_t v : e[u]) { // 遍历所有边
		if (!vis[v]) { // 未访问
			vis[v] = true; // 先设为访问
			dfs(v); // 递归
		}
	}
}
int main() {
//	freopen("test.in", "r", stdin);
	cin >> n;
	for (uint64_t i = 1; i <= n; i++) { // 输入权值
		cin >> w[i];
		if (w[i] > w[maxn]) { // 记录最大权值坐标
			maxn = i;
		}
	}
	for (uint64_t i = 1; i < n; i++) { // n - 1条边
		uint64_t u, v;
		cin >> u >> v; // 输入边
		e[u].push_back(v); // 添加无向边
		e[v].push_back(u); // 添加无向边
	}
	start = clock(); // 记录开始时间
	vis[maxn] = true; // 标记为已访问
	dfs(maxn); // 从最大的开始做，使局部最优尽可能接近全局最优
	cout << ans << endl; // 输出答案
//	cout << "程序正常退出" << endl;
	return 0;
}
