#include <bits/stdc++.h>
using namespace std;


const long long N = 2e5 + 5;
long long n;
long long a[N];
long long b[20][20];

signed main() {
	cin >> n;
	for (long long i = 1; i <= n; i++) {
		cin >> a[i];
		long long x = a[i] % 11;
		for (long long j = 1; j <= 10; j++) {
			x = x * 10 % 11;
			b[j][x]++;
		}
	}
	long long ans = 0;
	for (long long i = 1; i <= n; i++) {
		long long x = a[i];
		long long len = 0;
		while (x) {
			len++;
			x /= 10;
		}
		long long y = (11 - (a[i] % 11)) % 11;
		ans += b[len][y];
		long long t = ((long long)pow(10, len) % 11 * a[i] + a[i]) % 11;
		if (t == 0) ans --;

	}
	cout << ans << endl;
	return 0;
}
