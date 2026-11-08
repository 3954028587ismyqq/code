#include <unordered_map>
#include <iostream>
#include <cstdint>
#include <cctype>
using namespace std;

int n;
int a[21];
uint64_t s[21][21];
uint64_t ans;
unordered_map<uint64_t, size_t> dp[21][21];

int main() {
	int c;
	while ((c = getchar()) != EOF)
		if (isdigit((unsigned char)c))
			a[++n] = c - '0';
	
	for (int i = 1; i <= n; i++) {
		s[i][i] = a[i];
		for (int j = i + 1; j <= n; j++)
			s[i][j] = s[i][j-1] * 10 + a[j];
	}
	for (int l = 1; l <= n; l++) {
		dp[l][l][a[l]] = 1;
		for (int r = l + 1; r <= n; r++) {
			dp[l][r][s[l][r]] += 1;
			for (int m = l; m < r; m++) {
				uint64_t block = s[m+1][r];
				for (const auto& [x, c] : dp[l][m])
					dp[l][r][x + block] += c;
			}
		}
	}
	for (int i = 1; i < n; i++) {
		const auto& L = dp[1][i];
		const auto& R = dp[i+1][n];
		if (L.size() <= R.size()) {
			for (const auto& [x, c] : L) {
				auto it = R.find(x);
				if (it != R.end()) ans += c * it->second;
			}
		} else {
			for (const auto& [x, c] : R) {
				auto it = L.find(x);
				if (it != L.end()) ans += c * it->second;
			}
		}
	}
	
	cout << ans << endl;
	return 0;
}
