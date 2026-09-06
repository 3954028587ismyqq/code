#include <iostream>
using namespace std;


uint64_t k;
uint64_t n, a, b, c, x, y, d, t;
uint64_t exgcd(int64_t a, uint64_t b, uint64_t& x, uint64_t& y) {
	if (b == 0) {
		x = 1, y = 0;
		return a;
	}
	uint64_t x1, y1, gcd;
	gcd = exgcd(b, a % b, x1, y1);
	x = y1, y = x1 - a / b * y1;
	return gcd;
}
int main() {
	while (1) {
		scanf("%lld %lld %lld %lld", &a, &b, &c, &k);
		if (!(a | b | c | k)) break;
		uint64_t A, B, C;
		A = c, B = ((uint64_t)1 << k), C = b - a;
		// tc + km = B - A
		d = exgcd(A, B, x, y);
		if (C % d == 0) {
			t = B / d;
			// x = x1 * [b / d] % (m / d)
			printf("%lld\n", ((x * (C / d)) % t + t) % t);
		} else {
			printf("FOREVER\n");
		}
	}
	return 0;
}
/*
-735079951 -1582128075 3127817517 32 
 */
