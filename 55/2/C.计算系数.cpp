#include <iostream>
using namespace std;

const uint64_t mod = 10007;


uint64_t a, b, k, n, m;
uint64_t dp[1010][1010];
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
	cin >> a >> b >> k >> n >> m;
	dp[1][1] = 1;
	for (uint64_t i = 2; i <= k + 1; i++) {
		for (uint64_t j = 1; j <= i; j++) {
			dp[i][j] = (dp[i - 1][j] + dp[i - 1][j - 1]) % mod;
		}
	}
	cout << dp[k + 1][k - n + 1] * qmi(a, n, mod) % mod * qmi(b, m, mod) % mod << endl;
	return 0;
}
