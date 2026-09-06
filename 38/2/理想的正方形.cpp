#include <iostream>
using namespace std;
const int N = 1010, INF = 0x3fffffff;


int n, m, k, res = INF;
int w[N][N], q[N], ans[N];
int row_min[N][N], row_max[N][N];
int col_min[N], col_max[N];
void get_min(int* a, int* b, int top) {
	// a为比较的权值
	// b是保存结果的数组
	// top是n/m用于区分行列
	int hh = 0, tt = -1;
	for (int i = 1; i <= top; i++) {
		if (hh <= tt && q[hh] <= i - k) hh++; // 处理过期数据
		while (hh <= tt && a[q[tt]] >= a[i]) tt--; // 用更优的数据替代
		q[++tt] = i; // 压入列队
		b[i] = a[q[hh]]; // 保存当前最优解
	}
}
void get_max(int* a, int* b, int top) {
	// a为比较的权值
	// b是保存结果的数组
	// top是n/m用于区分行列
	int hh = 0, tt = -1;
	for (int i = 1; i <= top; i++) {
		if (hh <= tt && q[hh] <= i - k) hh++; // 处理过期数据
		while (hh <= tt && a[q[tt]] <= a[i]) tt--; // 用更优的数据替代
		q[++tt] = i; // 压入列队
		b[i] = a[q[hh]]; // 保存当前最优解
	}
}
int main() {
	cin >> n >> m >> k; // 在n * m的矩形中选出k * k的正方形，使最大值与最小值的差最小
	for (int i = 1; i <= n; i++) { // 输入矩阵
		for (int j = 1; j <= m; j++) {
			cin >> w[i][j];
		}
	}
	for (int i = 1; i <= n; i++) {
		get_min(w[i], row_min[i], m); // 第i行最小值
		get_max(w[i], row_max[i], m); // 第i行最大值
	}
	for (int j = k; j <= m; j++) { // 处理列
		for (int i = 1; i <= n; i++) ans[i] = row_min[i][j]; // 将整列的数据放入ans
		get_min(ans, col_min, n); // 获取最小值

		for (int i = 1; i <= n; i++) ans[i] = row_max[i][j]; // 将整列的数据放入ans
		get_max(ans, col_max, n); // 获取最小值

		for (int i = k; i <= n; i++) { // 计算最小差值
			if (col_max[i] - col_min[i] == 0) {
				printf("(%d, %d) ~ (%d, %d) ===>> %d - %d\n", i - k, j - k, i, j, col_max[i], col_min[i]);
			}
			res = min(res, col_max[i] - col_min[i]);
		}
	}
	cout << res << endl; // 输出答案
	return 0;
}
