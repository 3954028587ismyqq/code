#include<iostream>
using namespace std;


long long n, q, x, ans, a[10000005], l, m;
long long ksm(long long s, long long n) {
	if (!s) return 1;
	long long x = 1;
	while (n) {
		if (n & 1) x = x * s % m;
		s = s * s % m;
		n >>= 1;
	}
	return x % m;
}
int main() {
	cin >> n >> q;
	ans = m = n;
	for (int i = 2; i * i <= n; i++)
		if (n % i == 0) {
			ans = ans * (i - 1) / i;
			while (n % i == 0) {
				n /= i;
			}
		}
	if (n > 1) ans = ans * (n - 1) / n;
	n = ans;
	for (int i = 2; i * i <= n; i++)
		if (i * i == n)
			a[++l] = i;
		else {
			if (n % i == 0) {
				a[++l] = i;
				a[++l] = n / i;
			}
		}
	while (q--) {
		cin >> x;
		int f = 0;
		for (int i = 1; i <= l; i++)
			if (ksm(x, a[i]) == 1) {
				f = 1;
				break;
			}
		if (ksm(x, n) == 1 && !f)cout << 1 << "";
		else cout << 0 << "";
	}
	return 0;
}

