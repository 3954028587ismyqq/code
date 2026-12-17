#include <iostream>
using namespace std;


int n, s;
int x[5010];
int w[5010];
int a, b, h;
int dp[5010][5010];
int main() {
	cin >> n >> s >> a >> b;
	h = a + b;
	for (int i = 1; i <= n; i++) {
		cin >> x[i] >> w[i];
		if (x[i] > h) {
			i--, n--;
			continue;
		}
		for (int j = w[i]; j <= s; j++) {
			dp[i][j] = max(
				dp[i - 1][j], 
				dp[i - 1][j - w[i]] + 1
			);
//			cout << dp[i][j] << " ";
		}
//		cout << endl;
	}
	cout << dp[n][s] << endl;
	return 0;
}
