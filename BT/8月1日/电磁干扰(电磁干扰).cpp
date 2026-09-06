#include <bits/stdc++.h>
using namespace std;


long long n;
long long a[100010], b[100010], c[100010];
int main() {
	cin >> n; // 输入
	for (long long i = 1; i <= n; i++) {
		cin >> a[i];
		if (a[i] > n - 1) continue; // 在最右侧，没有必要
		long long x = i - n + a[i];
		b[max(0LL, x)]++; // 记数
	}
	long long cntl = 0; // 左边
	long long cntr = n - b[0]; // 右边不为0
	long long ans = 0;
	for (long long i = 1; i <= n; i++) { // 初始化
		ans += max(0LL, a[i] - (n - i));
	}
	for (long long i = 1; i <= n; i++) {
		if (a[i] > n - 1) { // 如果失效
			cntr--;
			ans -= (a[i] - (n - 1));
		}
		// 滑动
		ans -= cntr;
		ans += cntl;
		// 输出
		cout << ans << " ";
		ans += max(0LL, a[i] - n); // 计算贡献
		long long x = n - a[i] + i; // 左侧
		x = min(n + 1, x);
		c[max(i, x)]++; // 记数
		// 滑动
		cntr -= b[i];
		cntl += c[i];
	}
	return 0;
}
