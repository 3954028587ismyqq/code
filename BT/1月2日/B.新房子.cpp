#include <iostream>
using namespace std;


int t, n, m;
int a[500010];
int b[500010];
int dp[2][500010][2];
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> m;
		for (int i = 1; i <= m; i++) {
			for (int j = 1; j <= n; j++) {
				dp[i & 1][j][0] = max(dp[i & 1][j][1], dp[i & 1][j][0]);
				dp[i & 1][j][1] = max(dp[i & 1][j][1], 0);
				
			}
			
		}
		
	}
	return 0;
	
}
