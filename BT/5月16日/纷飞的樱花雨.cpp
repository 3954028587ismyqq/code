#include <iostream>
using namespace std;


long long q, n, k, temp, ans;
long long a[105];
int main() {
	cin >> q;
	while (q--) {
		ans = 0;
		cin >> n >> k;
		if (k == 0) {
			for (long long i = 1; i <= n; i++) {
				cin >> temp;
				a[i] = max(a[i - 1], temp);
			}
			for (long long i = 1; i <= n; i++) {
				a[i] += a[i - 1];
			}
			ans = a[n];
		} else if (n == 2) {
			cin >> a[1] >> a[2];
			if (k % 2) {
				swap(a[1], a[2]);
			}
			ans = max(a[1] * 2, a[1] + a[2]);
		} else {
			for (long long i = 1; i <= n; i++) {
				cin >> temp;
				ans = max(temp, ans);
			}
			ans *= n;
		}
		cout << ans << endl;
	}
	return 0;
}
