#include <iostream>
#include <cstring>
using namespace std;


int e, f, v, n;
int p, c, dp[100005];
int main() {
	memset(dp, 0x3f3f3f3f, sizeof(dp));
	dp[0] = 0;
	cin >> e >> f >> n;
	v = f - e;
	for (int i = 1; i <= n; i++) {
		cin >> p >> c;
		for (int j = c; j <= v; j++) {
			dp[j] = min(dp[j], dp[j - c] + p);
		}
	}
	if (dp[v] == 0x3f3f3f3f) {
		cout << "impossible." << endl;
	} else {
		cout << dp[v] << endl;
	}
	return 0;
}
