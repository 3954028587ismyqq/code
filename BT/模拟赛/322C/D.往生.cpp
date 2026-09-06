#include <iostream>
using namespace std;


int t;
int a[500005];
int b[500005];
int main() {
	cin >> t;
	while (t--) {
		int n, m, k, ans = 0, sum = 0, cnt = 0, f = -1, flag1 = 0, flag2 = 0;
		cin >> n >> m;
		cin >> a[1];
		for (int i = 2; i <= m; i++) {
			cin >> a[i];
			b[i] = a[i] - a[i - 1];
			if (b[i] >= 3) {
				flag1 = 1;
			}
			if (b[i] == 1) {
				flag2 = 1;
			}
		}
		b[1] = a[1] + n - a[m] - 1;
		if (b[1] >= 3) {
			flag1 = 1;
		}
		if (b[1] == 1) {
			flag2 = 1;
		}
		if (flag1 == 1 || flag2 == 0) {
			cout << "taixunle\n";
			continue;
		}
		for (k = 1; k <= m && (b[k] != 1 || b[(k == 1) ? m : (k - 1)] != 2); k++);
		for (int i = 1; i <= m; i++) {
			if (b[((k + i - 1) % m == 0) ? m : ((k + i - 1) % m)] == 1) {
				sum++;
			} else {
				if (sum == 1) {
					cnt++;
					ans = max(ans, cnt);
				} else {
					if (f == -1) {
						f = cnt;
					}
					cnt = 0;
				}
				sum = 0;
			}
		}
		if (f == -1) {
			cout << "taixunle\n";
			continue;
		}
		ans = max(ans, cnt + f);
		cout << ans / 2 * 6 + 8 << "\n";
	}
	return 0;
}
