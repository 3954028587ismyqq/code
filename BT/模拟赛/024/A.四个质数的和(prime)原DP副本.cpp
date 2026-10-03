#include <iostream>
#include <array>
#include <tuple>
using namespace std;


constexpr inline array<size_t, 100010> init() {
	size_t m = 0;
	array<bool, 100010> vis{};
	array<size_t, 100010> p{};
	for (size_t i = 2; i <= 100000; i++) {
		if (!vis[i]) p[++m] = i;
		for (size_t j = 1; p[j] && i <= 100000 / p[j]; j++) {
			vis[i * p[j]] = 1;
			if (i % p[j] == 0) break;
		}
	}
	return p;
}
int t, n;
int dp[100010];
int input[100010];
constexpr auto p = init();
int main() {
	cin >> t;
	for (int i = 1; i <= t; i++) {
		cin >> input[i];
		n = max(n, input[i]);
	}
	dp[0] = 1;
	for (size_t j = 1; j <= 4; j++) {
		for (size_t i = n; i >= 1; i--) {
			for (size_t k = 1; p[k] <= i && p[k]; k++) {
				dp[i] += dp[i - p[k]];
			}
		}
	}
	for (int i = 1; i <= t; i++) {
		cout << dp[input[i]] << endl;
	}
	return 0;
}
