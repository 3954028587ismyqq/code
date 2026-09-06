#include <iostream>
using namespace std;


int n, minn;
int a[550], sum;
int dp[550][550];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		sum += a[i];
		dp[i][i] = a[i];
	}
	for (int l = 2; l <= n; l++) { // 区间从小到大
		for (int i = 1; i + l - 1 <= n; i++) { // 枚举可行的左边界
			int j = i + l - 1; // 计算右边界
			dp[i][j] = 0; // 初始化dp值，防止未初始化
			for (int k = i; k <= j; k++) { // 枚举中间点
				int t = a[k]; // 直接获取当前点分值
				if (!(k == i || k == j)) { // 如果左右非边界
					t += min(dp[i][k - 1], dp[k + 1][j]); // 添加区间最大和
				}
				dp[i][j] = max(t, dp[i][j]); // 更新dp
			}
		}
	}
	cout << sum - dp[1][n] << endl; // 总分 - dogenya = dogwang
	return 0;
}
