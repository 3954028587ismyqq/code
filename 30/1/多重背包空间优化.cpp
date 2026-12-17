#include <iostream>
#include <cstring>
using namespace std;


int n, v;
int dp[1010];
int w[21], c[21], num[21];
int main() {
	cin >> n >> v;
	for (int i = 1; i <= n; i++) {
		cin >> w[i] >> c[i] >> num[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = v; j >= 1; j--) {
			for (int k = 0; k <= num[i]; k++) {
				if (j >= k * c[i]) {
					dp[j] = max(dp[j], dp[j - k * c[i]] + k * w[i]);
				} else {
					break;
				}
			}
		}
	}
	cout << dp[v] << endl;
	return 0;
}
