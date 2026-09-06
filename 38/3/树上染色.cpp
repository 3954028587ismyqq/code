#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


struct Node {
	int v, w;
};
int n, k;
int siz[2010], f[2010][2010];
vector<Node> edge[2010]; // 边集
inline int GetTreeLen(int me, int father) { // 获取树的节点数
	if (siz[me] != 0) return siz[me]; // 记忆化计算
	int sum = 0;
	for (int i = 0; i < edge[me].size(); i++) { // 枚举所有边
		int son = edge[me][i].v; 
		if (son == father) continue; // 跳过父节点
		sum += GetTreeLen(son, me); // 递归记数
	}
	return siz[me] = sum + 1; // 计入数数组并返回, 加上自己
}

void dp(int me, int father) { // DP函数
	f[me][0] = f[me][1] = 0; // 涂黑一个及以下0价值
	
	for (int i = 0; i < edge[me].size(); i++) { // 遍历边
		int son = edge[me][i].v; // 获取基本信息
		int w = edge[me][i].w;
		if (son == father) continue; // 跳过父节点
		dp(son, me); // 递归计算
		// 动态规划
		for (int j = min(k, siz[me]); j >= 0; j--) { // 
			for (int q = 0; q <= min(siz[son], j); q++) {
				if (f[me][j - q] == -1) continue;
				int sum = w * q * (k - q) + w * (siz[son] - q) * (n - k - siz[son] + q);
				f[me][j] = max(f[me][j - q] + f[son][q] + sum, f[me][j]);
			}
		}
	}
}
int main() {
	cin >> n >> k;
	memset(f, -1, sizeof(f));
	for (int i = 0; i < n - 1; i++) {
		int a, b, c;
		cin >> a >> b >> c;
		Node ab, ba;
		ab.v = b;
		ba.v = a;
		ab.w = ba.w = c;
		edge[a].push_back(ab);
		edge[b].push_back(ba);
	}
	GetTreeLen(1, 0);
	dp(1, 0);
	cout << f[1][k] << endl;
	return 0;
}
