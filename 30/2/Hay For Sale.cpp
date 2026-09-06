#include <iostream>
using namespace std;


int v, n;
int a[50005], dp[50005];
int main() {
	cin >> v >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = v; j >= a[i]; j--) {
			dp[j] = max(dp[j], dp[j - a[i]] + a[i]);
		}
	}
	cout << dp[v] << endl;
	return 0;
}
