#include <iostream>
#include <cstring>
#include <queue>
using namespace std;

const double EPS = 1e-6;
const double INF = 0x3fffffff;


int n, k;
int t[1010];
int w[1010];
double l, r, mid;
double dp[1010];
bool check(double x) {
	for (int i = 1; i <= k; i++) {
		dp[i] = -INF;
	}
	dp[0] = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = k; j >= 0; j--) {
			if (dp[j] != -INF) {
				int y = min(j + w[i], k);
				dp[y] = max(dp[j] + t[i] - x * w[i], dp[y]);
			}
		}
	}
	return dp[k] >= 0;
}
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> w[i] >> t[i];
		r = max(r, (double)t[i] / w[i]);
	}
	while (l + EPS < r) {
		mid = (l + r) / 2;
		if (check(mid)) {
			l = mid;
		} else {
			r = mid;
		}
//		cout << l << " " << r << endl;
	}
	cout << int(l * 1000 + EPS) << endl;
	return 0;
}
