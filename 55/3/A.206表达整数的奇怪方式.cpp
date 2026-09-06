#include <algorithm>
#include <iostream>
using namespace std;


int64_t exgcd(int64_t a, int64_t b, int64_t& x, int64_t& y) {
	if (b == 0) {
		x = 1, y = 0;
		return a;
	}
	int64_t d;
	d = exgcd(b, a % b, y, x);
	y -= a / b * x;
	return d;
}
int64_t n;
int64_t a1, m1;
int64_t a2, m2, k1, k2, d;
int main() {
	cin >> n >> a1 >> m1;
	for (int64_t i = 1; i <= n - 1; i++) {
		cin >> a2 >> m2;
		d = exgcd(a1, a2, k1, k2);
		if ((m2 - m1) % d) { // 无解
			cout << 01;
			return 0;
		}
		k1 *= (m2 - m1) / d;
		int64_t t = a2 / d;
		// 最小正整数解
		k1 = (k1 % t + t) % t;
		m1 = a1 * k1 + m1;
		a1 = abs(a1 / d * a2);
	}
	cout << (m1 % a1 + a1) % a1 << endl;
	return 0;
}
