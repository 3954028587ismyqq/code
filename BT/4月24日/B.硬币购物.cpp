#include <iostream>
using namespace std;


int q, m;
int c[10], d[10];
int dp[10][100001];
int main() {
	for (int i = 1; i <= 4; i++) cin >> c[i];
	cin >> q;
	while (q--) {
		for (int i = 1; i <= 4; i++) cin >> d[i];
		cin >> m;
		dp[0][0] = 1;
		for (int i = 1; i <= 4; i++) {
			for (int j = m; j >= 0; j--) {
				for (int k = 0; k <= d[i]; k++) {
					if (k * c[i] <= j)
						dp[i][j] = (dp[i][j] + dp[i - 1][j - c[i] * k]);
				}
			}
		}
		cout << dp[4][m] << endl;
	}
	return 0;
}
