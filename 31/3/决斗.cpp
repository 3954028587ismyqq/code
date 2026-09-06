#include <iostream>
using namespace std;


int n, x, ans = 0;
bool a[1010][1010], f[1010][1010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cin >> x;
			a[i][j] = a[i + n][j] = a[i][j + n] = a[i + n][j + n];
		}
	}
	for (int i = 1; i <= 2 * n - 1; i++) {
		f[i][i + 1] = true;
	}
	for (int j = 1; j <= 2 * n; j++) {
		for (int i = j - 1; i >= 1; i--) {
			if (j - i > n) {
				break;
			}
			for (int k = i + 1; k < j; k++) {
				f[i][j] |= f[i][k] && f[k][j] && (a[i][k] || a[j][k]);
			}
		}
	}
	for (int i = 1; i <= n; i++) {
		if (f[i][i + n]) {
			ans++;
		}
	}
	cout << ans << endl;
	for (int i = 1; i <= n; i++) {
		if (f[i][i + n]) {
			cout << i << endl;
		}
	}
	return 0;
}
