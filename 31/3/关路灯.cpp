#include <iostream>
using namespace std;


int n, c;
int a[60], w[60], s[60], f[60][60][5];
int dp(int l, int r, int k) {
	if (l == r) {
		if (l == c) return 0;
		else return 1 << 30;
	}
	if (f[l][r][k]) return f[l][r][k];
	if (k == 0) {
		f[l][r][0] = min(
			dp(l + 1, r, 0) + (a[l + 1] - a[l]) * (s[l] + s[n] - s[r]),
			dp(l + 1, r, 1) + (a[r] - a[l]) * (s[l] + s[n] - s[r])
	    );
	} else {
		f[l][r][1] =min(
			dp(l, r - 1, 0) + (a[r] - a[l]) * (s[l - 1] + s[n] - s[r - 1]),
			dp(l, r - 1, 1) + (a[r] -a[r - 1]) * (s[l - 1] + s[n] - s[r - 1])
		);
	}
	return f[l][r][k];
}
int main() {
	cin >> n >> c;
	for (int i = 1; i <= n; i++) {
		cin >> a[i] >> w[i];
		s[i] = s[i - 1] + w[i];
	}
	cout << min(dp(1, n, 0), dp(1, n, 1)) << endl;
	return 0;
}
