#include <algorithm>
#include <iostream>
#include <cstring>
using namespace std;


int n, sum = 0;
int a[550];
// 根据只使用前一个的性质进行状态压缩
// 1 & 1当前, (i ^ 1) & 1第i - 1个
int dp[550][100010]; // 前i笔钱分后两人相差j圆分得的钱数
int main() {
//	cout << ((0b10 ^ 1) & 1) << endl;
//	cout << ((0b11 ^ 1) & 1) << endl;
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		sum += a[i];
	}
	memset(dp, 128, sizeof(dp));
	dp[0][0] = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= sum; j++) {
			dp[i][j] = max({
				dp[i - 1][j], // 不要
				dp[i - 1][j + a[i]] + a[i], // 给钱多的,差值更大
				dp[i - 1][abs(j - a[i])] + a[i] // 给钱少的, 差值为abs(j - a[i]);
			});
		}
	}
	//	dp[n][0] / 2 + (sum - dp[n][0])
	// =dp[n][0] / 2 + sum - dp[n][0]
	// =(dp[n][0] / 2 - dp[n][0]) + sum
	// =sum + dp[n][0] / 2
	cout << sum - dp[n][0] / 2 << endl;
	return 0;
}
/*
11
 1
 0

10
 0
 1
*/
