#include <iostream>
using namespace std;


int n;
int a[210];
int f[210][210];
int dp(int l, int r) {
	if (l == r) return 0;
	if (f[l][r]) return f[l][r];
	f[l][r] = 0;
	for (int i = l; i < r; i++) {
		f[l][r] = max(f[l][r], dp(l, i) + dp(i + 1, r) + a[l] * a[i + 1] * a[r + 1]);
	}
	return f[l][r];
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		a[i + n] = a[i];
	}
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		ans = max(ans, dp(i, i + n - 1));
	}
	cout << ans << endl;
	return 0;
}
