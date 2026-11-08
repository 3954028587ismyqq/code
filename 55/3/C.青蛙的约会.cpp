#include <iostream>
using namespace std;


int64_t exgcd(int64_t a, int64_t b, int64_t &x, int64_t &y) {
	if (b == 0) {
		x = 1;
		y = 0;
		return a;
	}
	int64_t d = exgcd(b, a % b, y, x);
	y -= (a / b) * x;
	return d;
}
int main() {
	int64_t x, y, m, n, L;
	cin >> x >> y >> m >> n >> L;
	int64_t a = m - n;
	int64_t b = y - x;
	if (a < 0) {
		a = -a;
		b = -b;
	}
	int64_t k, t;
	int64_t d = exgcd(a, L, k, t);
	if (b % d != 0) {
		cout << "Impossible" << endl;
	} else {
		int64_t mod = L / d;
		int64_t ans = (k * (b / d) % mod + mod) % mod;
		if (ans == 0) {
			ans = mod;
		}
		cout << ans << endl;
	}
	return 0;
}
