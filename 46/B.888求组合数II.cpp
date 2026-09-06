#include <iostream>
using namespace std;


long long qpow(long long a, long long b, long long mod) {
	static long long ans, x;
	ans = 1, x = a;
	while (b) {
		if (b & 1) ans = ans * x % mod;
		x = x * x % mod;
		b >>= 1;
	}
	return ans;
}
long long n, a, b, p;
long long f[100010];
long long v[100010];
int main() {
	f[0] = v[0] = 1;
	for (long long i = 1; i <= 100000; i++) {
		f[i] = f[i - 1] * i % mod;
//		if (i < 11) {
//			cout << v[i - 1] << " " << qpow(i, mod - 2, mod) << " ";
//		}
		v[i] = (long long)v[i - 1] * qpow(i, mod - 2, mod) % mod;
	}
	scanf("%lld", &n);
	// c++最新运算符"-->"
	while (n --> 0) {
		scanf("%lld%lld", &a, &b);
//		cout << f[a] << " " << v[b] << " " << v[a - b] << endl;
		printf("%lld\n", ((f[a] * v[b]) % mod * v[a - b]) % mod);
	}
	return 0;
}
