#include <iostream>
using namespace std;


int n;
int dp[1000010];
int a[21]{1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, 131072, 262144, 524288, 0x3fffffff};
int main() {
	cin >> n;
	dp[0] = 1;
	for (int i = 0; a[i] <= n; i++) {
		for (int j = a[i]; j <= n; j++) {
			dp[j] = (dp[j] + dp[j - a[i]]) % (int)1e9;
		}
	}
	cout << dp[n] << endl;
	return 0;
}
