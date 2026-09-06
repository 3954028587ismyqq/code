#include <iostream>
using namespace std;

const uint64_t MOD = 100003;


int64_t n, m;
int64_t qpow(int64_t n, int64_t m, int64_t p) {
	static int64_t x, ans;
	x = n, ans = 1;
	while (m) {
		if (m & 1) ans = ans * x % p;
		x = x * x % p;
		m >>= 1;
	}
	return ans;
}
int main() {
	scanf("%lld%lld", &m, &n);
	printf("%lld\n", (qpow(m, n, MOD) - m * qpow(m - 1, n - 1, MOD) % MOD + MOD) % MOD);
	return 0;
}
