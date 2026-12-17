#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int main() {
	int T;
	cin >> T;
	while (T--) {
		int m, k, t1, t2;
		cin >> m >> k >> t1 >> t2;
		vector<long long> dp(m + 1, LLONG_MAX);
		dp[0] = 0;
		int wool = 0;
		int time = 0;
		while (true) {
			if (time % k == 0) {
				wool++;
			}
			vector<long long> new_dp = dp;
			for (int i = 0; i < m; ++i) {
				if (dp[i] != LLONG_MAX) {
					if (wool > 0) {
						new_dp[i + 1] = min(new_dp[i + 1], dp[i] + t1);
					}
					new_dp[i + 1] = min(new_dp[i + 1], dp[i] + t2);
					if (i > 0) {
						new_dp[i - 1] = min(new_dp[i - 1], dp[i] + t2);
					}
				}
			}
			dp = new_dp;
			time++;
			if (all_of(dp.begin() + 1, dp.end(), [](long long x) { return x != LLONG_MAX; })) {
				break;
			}
		}
		for (int i = 1; i < m + 1; ++i) {
			cout << dp[i] << " ";
		}
		cout << endl;
	}
	return 0;
}

