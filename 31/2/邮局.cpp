#include <algorithm>
#include <iostream>
#include <cstring>
using namespace std;


int n, m;
int a[400];
int dp[40][400];
int dis(int x, int y) { // 从x ~ y的最小值
	int mid = (x + y) / 2;
	int sum = 0;
	for (int i = x; i <= y; i++) {
		sum += abs(a[i] - a[mid]); // 累计距离
	}
	return sum;
}
int main() {
	memset(dp, 127, sizeof(dp));
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	sort(a + 1, a + n + 1); // 排序
	dp[0][0] = 0;
	for (int i = 1; i <= m; i++) { // 村子数
		for (int j = 1; j <= n; j++) { // 邮局数
			for (int k = i - 1; k <= j - 1; k++) { // 邮局插入位置
				dp[i][j] = min(dp[i][j], dp[i - 1][k] + dis(k + 1, j)); // 状态转移方程
			}
		}
	}
	cout << dp[m][n] << endl;
	return 0;
}
