#include <iostream>
using namespace std;

int mod = 988244353;


int n;
int a[30];
int f[30][1010];
int c[1010][1010];
int main() {
	for (int i = 0; i <= 1000; i++) {
		c[i][0] = 1;
	}
	for (int i = 1; i <= 1000; i++) {
		for (int j = 1; j <= i; j++) {
			c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % mod;
		}
	}
	cin >> n;
	for (int i = 1; i <= 26; i++) cin >> a[i];
	f[0][0] = 1;
	for (int i = 1; i <= 26; i++) {
		for (int j = 0; j <= n; j++) {
			for (int k = 0; k <= min(j, a[i]); k++) {
				f[i][j] = (f[i][j] + 1LL * f[i - 1][j - k] * c[j][k] % mod) % mod;
			}
		}
	}
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		ans = (ans + f[26][i]) % mod;
	}
	cout << ans << endl;
	return 0;
}
