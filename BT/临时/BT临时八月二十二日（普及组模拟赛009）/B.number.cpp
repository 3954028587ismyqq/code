#include <iostream>
using namespace std;


long long t, n, m, ans;
int main() {
	cin >> t;
	while (t--) {
		ans = 0;
		cin >> n >> m;
		if (m == 0) {
			cout << 0 << endl;
			continue;
		}
		for (long long i = m; i <= n; i += m) {
			if (i % 10 == 0) {
				ans *= n / i; // 为一个循环
				i *= n / i; // 处理多余数据
			}
			ans += i % 10;
		}
		cout << ans << endl;
	}
	return 0;
}
