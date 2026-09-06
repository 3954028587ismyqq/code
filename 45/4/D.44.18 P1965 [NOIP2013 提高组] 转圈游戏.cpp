#include <iostream>
using namespace std;


uint64_t n, m, k, x;
uint64_t qpow(uint64_t n, uint64_t m, uint64_t p) {
	static uint64_t x, ans;
	x = n, ans = 1;
	while (m) {
		if (m & 1) ans = ans * x % p;
		x = x * x % p;
		m >>= 1;
	}
	return ans;
}
int main() {
	scanf("%lld%lld%lld%lld", &n, &m, &k, &x);
	printf("%lld\n", (x + m * qpow(10, k, n) % n) % n);
	return 0;
}
