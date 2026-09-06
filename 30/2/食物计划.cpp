#include <iostream>
using namespace std;


int v1, v2, n;
int w1[100], w2[100], v[100];
int dp[600][600];
int main() {
	cin >> v1 >> v2 >> n;
	for (int i = 1; i <= n; i++) {
		cin >> w1[i] >> w2[i] >> v[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = v1; j >= w1[i]; j--) {
			for (int k = v2; k >= w2[i]; k--) {
				dp[j][k] = max(dp[j][k], dp[j - w1[i]][k - w2[i]] + v[i]);
			}
		}
	}
	cout << dp[v1][v2] << endl;
	return 0;
}
