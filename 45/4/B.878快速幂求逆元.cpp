#include <iostream>
using namespace std;


uint64_t n, a, p;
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
	scanf("%lld", &n);
	while (n--) {
		scanf("%lld%lld", &a, &p);
		if (max(a, p) % min(a, p) == 0) {
			printf("impossible\n");
			continue;
		}
		printf("%lld\n", qpow(a, p - 2, p));
	}
	return 0;
}
