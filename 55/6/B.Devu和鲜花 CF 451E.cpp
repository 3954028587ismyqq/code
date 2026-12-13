#include <unordered_map>
#include <iostream>
using namespace std;

const int64_t mod = 1e9 + 7;


int64_t a[25];
int64_t n, m, ans;
inline int64_t qmi(int64_t x) {
	int64_t res = 1, p = mod - 2;
	while (p) {
		if (p & 1) res = (res * x) % mod;
		p >>= 1;
		x = (x * x) % mod;
	}
	return res;
}
long long C(long long b) {
	int64_t r = n - 1;
	if (b < r) return 0; // 包括 b < 0 的情况
	
	long long num = 1, den = 1;
	for (int64_t i = 1; i <= r; i++) {
		num = num * ((b - i + 1) % mod) % mod;
		den = den * i % mod;
	}
	return num * qmi(den) % mod;
}
int main() {
	cin >> n >> m;
	for (int64_t i = 0; i < n; i++) {
		cin >> a[i];
	}
	for (int64_t i = 0; i < (1 << n); i++) {
		int64_t b = n + m - 1, f = 1;
		for (int64_t j = 0; j < n; j++) {
			if ((1 << j) & i) {
				f = -f;
				b -= a[j] + 1;
			}
		}
//		cout << i << "\n";
		ans = (ans + f * C(b)) % mod;
		ans = (ans + mod) % mod;
	}
	cout << ans << endl;
	return 0;
}
