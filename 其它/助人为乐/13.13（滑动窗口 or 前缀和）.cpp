//#include <iostream>
//using namespace std;
//
//
//int n, k, sum, ans;
//int a[100010];
//int main() {
//	cin >> n >> k;
//	for (int i = 1; i <= n; i++) {
//		cin >> a[i];
//		// 将范围向右移动
//		// 第i - k个会移出范围
//		// 第i个会移入范围
//		// 将对应值去除/累加
//		if (i <= k) sum += a[i];
//		else sum = sum - a[i - k] + a[i];
//		ans = max(ans, sum); // 统计最大值
//	}
//	cout << ans << endl;
//	return 0;
//}
#include <bits/stdc++.h>
using namespace std;


int n, k;
long long a[100005], sum[100005];
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		sum[i] = sum[i - 1] + a[i]; // 前缀和
	}
	int maxx = 0;
	for (int i = 1; i <= n - k + 1; i++) {
		if (maxx < sum[i + k - 1] - sum[i - 1]) { // 更新更大值(也可用max)
			// 从范围开始处(i) ~ 范围结束处(i + k - 1)
			maxx = sum[i + k - 1] - sum[i - 1];
		}
	}
	cout << maxx << endl;
	return 0;
}
