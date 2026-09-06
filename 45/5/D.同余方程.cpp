#include <iostream>
using namespace std;


int64_t n, a, b, m, x, y, d, t;
int64_t exgcd(int64_t a, int64_t b, int64_t& x, int64_t& y) {
	if (b == 0) {
		x = 1, y = 0;
		return a;
	}
	int64_t x1, y1, gcd;
	gcd = exgcd(b, a % b, x1, y1);
	x = y1, y = x1 - a / b * y1;
	return gcd;
}
int main() {
	scanf("%lld %lld", &a, &b);
	d = exgcd(a, b, x, y);
	if (1 % d == 0) {
		t = b / d;
		printf("%lld\n", (x * (1 / d) % t + t) % t);
	} else {
		printf("impossible\n");
	}
	return 0;
}
