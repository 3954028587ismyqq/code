#include <iostream>
using namespace std;

const uint64_t mod = 998244353;


uint64_t t;
uint64_t n, m;
uint64_t pow(uint64_t x, uint64_t y) {
	uint64_t res = 1;
	while (y) {
		if (y & 1)
			res = (res * x) % mod;
		x = (x * x) % mod;
		y >>= 1;
	}
	return res;
}
int main() {
	cin >> t;
	while (t--) {
		uint64_t a, b, c;
		cin >> n >> m;
		if (n > m) swap(n, m);
		if (n == m) {
			uint64_t z = pow(10, m - 1);
			a = 81 * z % mod * z % mod * (3 * m + 2) % mod;
			b = (49 * z % mod - 4) * z % mod;
			cout << (a + b) % mod << endl;
		} else {
			int64_t y = pow(10, n - 1);
			uint64_t z = pow(10, m - 1);
			a = 81 * y % mod * z % mod * (2 * m % mod + n + 2) % mod;
			b = 9 * y % mod * y % mod;
			c = 9 * y % mod * (9 * y % mod - 1) % mod * 499122177 % mod;
			cout << (a + b + c) % mod << endl;
		}
	}
	return 0;
}
