#include <iostream>
using namespace std;


uint64_t n;
uint64_t a, p;
uint64_t qmi(uint64_t a, uint64_t b, uint64_t p) {
	uint64_t res = 1;
	while (b) {
		if (b & 1) res = (res * a) % p;
		a = (a * a) % p;
		b >>= 1;
	}
	return res;
}
int main() {
	cin >> n;
	while (n--) {
		cin >> a >> p;
		uint64_t res = qmi(a, p - 2, p);
		if (a * res % p == 1) cout << res << endl;
		else cout << "impossible" << endl;
	}
	return 0;
}
