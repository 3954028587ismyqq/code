#include <iostream>
#include <cstring>
using namespace std;
const int INF = 0x3f3f3f3f;


int u, v;
int N, K, F;
int cnt[200][200];
int dp[200][200];
int main() {
	cin >> N >> K >> F;
	for (int i = 1; i <= F; i++) {
		cin >> u >> v;
		if (u > v) swap(u, v);
		for (int a = 1; a <= u; a++) {
			for (int b = v; b <= N; b++) {
				cnt[a][b]++;
			}
		} 
	}
	memset(dp, -INF, sizeof(dp));
	dp[0][0] = 0;
	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= K; j++) {
			for (int k = 0; k <= i - 2; k++) {
				if (dp[k][j - 1] != -INF) {
					dp[i][j] = max(dp[i][j], cnt[k + 1][i] + dp[k][j - 1]);
				}
			}
		}
	}
	cout << dp[N][K] << endl;
	return 0;
}
