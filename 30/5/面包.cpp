#include <iostream>
using namespace std;


int n, t, k, ans = 0;
int v[200], h[200];
int f[1500];
int main() {
	cin >> n >> t >> k;
	for (int i = 1; i <= n; i++) {
		cin >> v[i] >> h[i];
		if (h[i] >= k) continue; // 先dp小于k的部分
		for (int j = h[i]; j <= t; j++) {
			f[j] = max(f[j], f[j - h[i]] + v[i]);
		}
	}
	for (int i = 0; i <= t; i++) { // 计算出不被压扁的最大值
		ans = max(ans, f[i]);
	}
	for (int i = 1; i <= n; i++) {
		for (int j = h[i] * 4 / 5; j <= t; j++) { // 全部压扁再计算
			f[j] = max(f[j], f[j - h[i] * 4 / 5] + v[i]);
		}
	}
	for (int i = 1; i <= n; i++) {
		if (h[i] < k) continue; // 在最上面添加大面包，确保其他面包全被压扁
		for (int j = h[i]; j <= t; j++) {
			ans = max(ans, f[j - h[i]] + v[i]);
		}
	}
	cout << ans << endl;
	return 0;
}
