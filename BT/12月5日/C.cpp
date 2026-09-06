#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;


int n, m;
bool turn;
int w1, w2;
string fruits;
// dp[i][j][k] = 第i个水果来时, 切了j个, 朝向为k的最小体力消耗
int dp[1010][1010][2];
int inf;
int main() {
	cin >> n >> m;
	cin >> fruits;
	fruits = " " + fruits;
	memset(dp, 0x3f, sizeof(dp));
	inf = dp[0][0][0];
	// 什么都还没切的时候朝右，左边不可达
	dp[0][0][1] = 0;
	for (int i = 1; i <= n; i++) {
		fruits[i] -= '0';
		turn = fruits[i] > 2;
		// 朝左边的时候，切这个水果的代价
		w1 = (turn ? 6 : 0) + (fruits[i] & 1 ? 3 : 2);
		// 朝右边的时候，切这个水果的代价
		w2 = (turn ? 0 : 6) + (fruits[i] & 1 ? 3 : 2);
		for (int j = 0; j <= i; j++) {
			dp[i][j][0] = min(dp[i][j][0], dp[i - 1][j][0]);
			dp[i][j][1] = min(dp[i][j][1], dp[i - 1][j][1]);
			if (j > 0) {
				dp[i][j][turn] = min({
					dp[i][j][turn],
					dp[i - 1][j - 1][0] + w1,
					dp[i - 1][j - 1][1] + w2
				});
			}
		}
//		cout << "\033[32";
//		for (int j = 0; j <= n; j++) {
//			if (dp[i][j][0] == inf) {
//				cout << "\033[31minf\033[32m\t";
//			} else {
//				cout << dp[i][j][0] << "\t";
//			}
//		}
//		cout << endl;
//		for (int j = 0; j <= n; j++) {
//			if (dp[i][j][1] == inf) {
//				cout << "\033[31minf\033[32m\t";
//			} else {
//				cout << dp[i][j][1] << "\t";
//			}
//		}
//		cout << "\033[0m" << endl << endl;
	}
	int ans = 0;
	for (int j = 0; j <= n; j++) {
		if (dp[n][j][0] <= m || dp[n][j][1] <= m) {
			ans = j;
		}
	}
	cout << ans << endl;
	return 0;
}
