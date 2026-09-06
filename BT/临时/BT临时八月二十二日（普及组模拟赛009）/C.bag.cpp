#include <iostream>
#include <algorithm>
using namespace std;


struct Node {
	int in, out;
	int w, s, v;
	bool operator<(Node t) {
		if (out != t.out) return out < t.out;
		return in > t.in;
	}
} a[550];
int n, s, ans;
int dp[1010][1010]; // 前i个j容量的最大价值
int g[1010]; // i时之前最大价值
int main() {
	cin >> n >> s;
	for (int i = 1; i <= n; i++) {
		cin >> a[i].in >> a[i].out >> a[i].w >> a[i].s >> a[i].v;
	}
	sort(a + 1, a + n + 1);
	a[n + 1].in = 0;
	a[n + 1].out = a[n].out + 1; // 确保不被计入
	a[n + 1].s = s; // 最大体积
	for (int i = 1; i <= n + 1; i++) { // n + 1方便统计
		for (int j = a[i].w; j <= s; j++) { // 从a[i].w防止负数
			int p = a[i].in;
			g[p] = 0;
			for (int k = 1; k < i; k++) { // 枚举中间点
				if (a[k].in >= a[i].in) { // 只要在当前之后的
					while (p < a[k].out) { // 填充从i的开始 ~ k的结尾
						p++, g[p] = g[p - 1];
					}
					g[p] = max(g[p], g[a[k].in] + dp[k][min(a[i].s, j - a[i].w)]); // 处理p(a[k].out)时
					// 添加k之前 + 前k个物品容量为负重与剩余空间的最小值的最大价值
				}
			}
			dp[i][j] = g[p] + a[i].v; // i之前 + i的价值
		}
	}
	cout << dp[n + 1][s] << endl;
	return 0;
}
