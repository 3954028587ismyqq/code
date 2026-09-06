#include <iostream>
#include <algorithm>
using namespace std;


int n, m, l, r, k, x;
int s[1000010];
int dp[1000010][20];
int b[20], logg[1000010];
int last[2000010];
inline int vis(int l, int r) {
	int s = logg[r - l + 1];
	return max(dp[l][s], dp[r - b[s] + 1][s]);
}
int main() {
	cin >> n >> m;
	for (int i = 0; i <= 20; i++) {
		b[i] = 1 << i;
	}
	logg[0] = -1;
	for (int i = 1; i < 1000010; i++) {
		logg[i] = logg[i >> 1] + 1;
	}
	for (int i = 1; i <= n; i++) {
		cin >> x;
		x += 1000000;
		s[i] = max(s[i - 1], last[x] + 1);
		dp[i][0] = i - s[i] + 1;
		last[x] = i;
	}
	for (int i = 1; i <= 19; i++) {
		for (int j = 1; j + b[i] - 1 <= n; j++) {
			dp[j][i] = max(dp[j][i - 1], dp[j + b[i - 1]][i - 1]);
		}
	}
	while (m--) {
		cin >> l >> r;
		l++, r++;
		if (s[r] < l) {
			k = r + 1;
		} else {
			k = lower_bound(s + 1, s + n + 1, l) - s;
		}
		int ans = 0;
		if (k > l) {
			ans = k - l;
		}
		if (k <= r) {
			ans = max(ans, vis(k, r));
		}
		cout << ans << endl;
	}
	return 0;
}
