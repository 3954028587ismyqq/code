#include<iostream>
#include<algorithm>
#include<cstring>
using namespace std;


const int INF = 1e9;
int dp[1 << 13][12];
int st[12][12];
int main() {
	int n;
	while(cin >> n && n) {
		n++;
		memset(st, 0x3f, sizeof st);
		memset(dp, 0x3f, sizeof dp);
		for(int i = 0; i < n; i++) {
			for(int j = 0; j < n; j++) {
				int x;
				cin >> x;
				st[i][j] = x;
			}
		}
		for(int k = 0; k < n; k++) {
			for(int i = 0; i < n; i++) {
				for(int j = 0; j < n; j++)
					st[i][j] = min(st[i][j], st[i][k] + st[k][j]);
			}
		}
		for(int i = 0; i < (1 << n); i++) {
			for(int j = 0; j < n; j++) {
				if(!((i >> j) & 1)) {
					int s = (1 << j);
					dp[s][j] = st[0][j];
					for(int k = 0; k < n; k++) {
						if((i >> k) & 1) {
							dp[i | s][j] = min(dp[i | s][j], dp[i][k] + st[k][j]);
						}
					}
				}
			}
		}
		int ans = INF;
		for(int j = 1; j < n; j++) {
			ans = min(ans, dp[(1 << n) - 2][j] + st[j][0]);
		}
		cout << ans << endl;
	}
	return 0;
}

