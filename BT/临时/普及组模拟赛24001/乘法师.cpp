#include <iostream>
using namespace std;


long long ans, sum;
long long t, n, v, l, r, k;
int a[100010], b[100010];
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> v;
		k = 0;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
			if (!a[i]) b[++k] = i;
		}
		b[++k] = n + 1;
		if (!v) {
			cout << n * (n + 1) / 2 << endl;
			continue;
		}
		ans = 0;
		for (int i = 1; i <= k; i++) {
			l = b[i - 1] + 1;
			r = b[i] - 1;
			sum = 1;
			for (int j = l; j <= r; j++) {
				sum *= a[j];
				while (l <= j && sum >= v) {
					ans += r - j + 1;
					sum /= a[l++];
				}
			}
		}
		cout << ans << endl;
	}
	return 0;
}
