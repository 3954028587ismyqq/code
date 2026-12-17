#include <unordered_map>
#include <iostream>
using namespace std;

const uint64_t mod = 1e9 + 7;


int n, k;
uint64_t a[1010];
uint64_t dp[2][100010];
int main() {
	cin >> n >> k;
	dp[0][0] = 1;
	for (uint64_t i = 1; i <= n; i++) {
		cin >> a[i];
		a[i] %= k;
		for (uint64_t j = 0; j <= k - 1; j++) {
			uint64_t p = (j - a[i] + k) % k;
			dp[i & 1][j] = (dp[~i & 1][j] + dp[~i & 1][p] + mod) % mod;
		}
	}
	cout << (dp[n & 1][0] - 1 + mod) % mod << endl;
	return 0;
}
