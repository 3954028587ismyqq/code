#include <iostream>
#include <cstring>
using namespace std;


int n, m;
int f[100][100];
int dp[100][100];
bool a[100][100];
int main() {
	memset(dp, 127, sizeof(dp));
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> a[i][j];
		}
	}
	dp[1][1] = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (a[i][j]) continue;
			dp[i][j] = min(dp[i][j], min({dp[i - 1][j], dp[i + 1][j], dp[i][j - 1], dp[i][j + 1]}) + 1);
		}
	}
	cout << dp[n][m] << endl;
	return 0;
}
/*
5 5
0 0 0 1 0
1 1 0 0 0
0 0 0 0 1
0 1 1 1 0
0 0 0 0 0
*/
