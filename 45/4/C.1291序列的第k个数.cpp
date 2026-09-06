#include <iostream>
using namespace std;


int64_t t, a, b, c, k;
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
	scanf("%lld", &t);
	while (t--) {
		scanf("%lld%lld%lld%lld", &a, &b, &c, &k);
		if (b - a == c - b) {
			printf("%lld\n", (c + (k - 3) * (b - a)) % 200907);
		} else {
			printf("%lld\n", c * qpow(c / b, k - 3, 200907) % 200907);
		}
	}
	return 0;
}
/*
7
5 10 9 7
9 7 5 7
8 5 9 7
6 10 10 9
9 5 6 5
5 10 9 8
6 6 10 6
*/
