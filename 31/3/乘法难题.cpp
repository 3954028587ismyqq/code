#include <iostream>
#include <cstring>
using namespace std;


int n;
int a[200];
int f[200][200];
int dp(int l, int r) {
	if (l + 1 == r) return 0;
	if (f[l][r]) return f[l][r];
	f[l][r] = 0x3f3f3f3f;
	for (int i = l + 1; i <= r - 1; i++) {
		f[l][r] = min(f[l][r], dp(l, i) + dp(i, r) + a[l] * a[i] * a[r]);
	}
	return f[l][r];
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	cout << dp(1, n) << endl;
	return 0;
}
