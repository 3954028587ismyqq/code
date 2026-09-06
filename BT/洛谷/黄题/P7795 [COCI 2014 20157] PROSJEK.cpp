#include <iostream>
using namespace std;


int n, k, l;
int a[300010];
double ans = 0, sum = 0;
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		if (i <= k) sum += a[i]; // 累加k个
	}
	int l = 1, r = k;
	while (r <= n) {
		if (a[++r] < sum / (r - l + 1)) continue; // 如果加入第r个没有贡献,就不加他
		sum += a[r];
		// 如果长度>k(移动完后至少为k) 且 当前值<=平均值(没有贡献) 就删除他
		while ((r - l + 1) > k && a[l] <= sum / (r - l + 1)) sum -= a[l], l++;
		ans = max(sum / (r - l + 1), ans); // 更新最大平均值 
	}
	cout << ans << endl;
	return 0;
}
