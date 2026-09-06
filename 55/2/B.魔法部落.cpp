#include <iostream>
using namespace std;

const uint64_t mod = 1e9 + 7;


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
	cout << (qmi(3, n + 1, mod) - 1 + mod) % mod * qmi(2, mod - 2, mod) % mod << endl;
	return 0;
}
