#include <iostream>
using namespace std;

const uint64_t mod = 1e9 + 7;


uint64_t n; // <= 2e5
uint64_t ans, f;
int main() {
	cin >> n;
	f = 1;
	for (uint64_t i = 1; i < n; i++) {
		f = (f * i) % mod;
		ans += i % 5;
	}
	cout << ((ans + n % 5) * f) % mod << endl;
	return 0;
}
