#include <iostream>
using namespace std;

const unsigned int mod = 1e9 + 7;

unsigned int n, m;
unsigned int a[1000010];
unsigned int dp[1 << 20];
int main() {
	cin >> n >> m;
	for (unsigned int i = 1; i <= n; i++) {
		unsigned int k;
		cin >> k;
		for (unsigned int j = 1; j <= k; j++) {
			unsigned int x;
			cin >> x;
			a[i] |= (1 << (x - 1));
		}
		dp[a[i]] = 1;
	}
	for (unsigned int i = 1; i <= n; i++) {
		for (unsigned int j = (1 << m) - 1; j >= 0 ; j--) {
			dp[j | a[i]] = (dp[j | a[i]] + (dp[a[i]] * dp[j] % mod)) % mod;
			if (j == 0)break;
		}
	}
	cout << dp[(1 << m) - 1] << endl;
	cout << endl;
	for (unsigned int j = 0; (int)j <= (1 << m) - 1; j++) {
		cout << dp[j] << " ";
	}
	cout << endl;
	return 0;
}
