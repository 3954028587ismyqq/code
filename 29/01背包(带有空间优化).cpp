#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;


int n, v;
bool f = 0;
int dp[2][1010];
int w[21], c[21];
int main() {
	cin >> n >> v;
	for (int i = 1; i <= n; i++) {
		cin >> w[i] >> c[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= v; j++) {
			if (j >= c[i]) {
				dp[f][j] = max(dp[1 - f][j], dp[1 - f][j - c[i]] + w[i]);
			} else {
				dp[f][j] = dp[1 - f][j];
			}
		}
		f = 1 - f;
	}
	cout << dp[1 - f][v] << endl;
	return 0;
}
