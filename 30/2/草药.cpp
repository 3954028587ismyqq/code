#include <iostream>
using namespace std;


int t, m;
int c[2000], v[2000];
int dp[2000];
int main() {
	cin >> t >> m;
	for (int i = 1; i <= m; i++) {
		cin >> c[i] >> v[i];
	}
	for (int i = 1; i <= m; i++) {
		for (int j = t; j >= c[i]; j--) {
			dp[j] = max(dp[j - c[i]] + v[i], dp[j]);
		}
	}
	cout << dp[t] << endl;
	return 0;
}
