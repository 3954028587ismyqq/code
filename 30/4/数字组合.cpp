#include <iostream>
#include <cstring>
using namespace std;


long long t;
long long a[] {
	0, 1, 2, 4, 8,
	16, 32, 64, 128, 256,
	512, 1024, 2048, 4096, 8192,
	16384, 32768, 65536, 131072, 262144,
	524288
};
long long dp[1000010];
int  main() {
	cin >> t;
	dp[0] = 1;
	for (long long i = 1; i <= 20; i++) {
		for (long long j = a[i]; j <= t; j++) {
			dp[j] += dp[j - a[i]];
			dp[j] %= 1000000000;
		}
	}
	cout << dp[t] << endl;
	return 0;
}
