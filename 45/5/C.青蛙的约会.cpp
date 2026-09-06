#include <iostream>
using namespace std;


int64_t x, y, m, n, l, d, t, a, b;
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
	scanf("%lld %lld %lld %lld %lld", &x, &y, &m, &n, &l);
	a = (m - n), b = (y - x);
	if (a < 0) a = -a, b = -b;
	// t(m - n) + km = y - x
	d = exgcd(a, l, x, y);
	if (b % d == 0) {
		t = l / d;
		printf("%lld\n", ((x * (b / d)) % t + t) % t);
	} else {
		printf("Impossible\n");
	}
	return 0;
}
