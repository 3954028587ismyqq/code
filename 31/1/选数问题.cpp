#include <iostream>
#include <algorithm>
using namespace std;
const int N = 1e6 + 5;
int a[N], dp[N], sum[N];

int main() {
	int n, k;
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	int mx = 0;
	for (int i = 1; i <= n; i++) {
		sum[i] = sum[i - 1] + a[i];
		if (i >= k) {
			mx = max(mx, dp[i - k]);
			dp[i] = mx + sum[i] - sum[i - k];
		}
	}
	for (int i = 0; i <= n; i++) {
		mx = max(mx, dp[i]);
	}
	cout << mx << endl;
	return 0; 
}
