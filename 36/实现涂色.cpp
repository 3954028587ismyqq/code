#include <iostream>
#include <string>
#include <algorithm>
#include <cstring>
using namespace std;


string a;
int n;
int dp[55][55];
int dfs(int l, int r) {
	if (l == r) {
		return dp[l][r] = 1;
	}
	if (dp[l][r] != -1) {
		return dp[l][r];
	}
	dp[l][r] = 1 << 30;
	if (a[l] == a[r]) {
		dp[l][r] = min(dfs(l + 1, r), dfs(l, r - 1));
	}
	for (int k = l; k < r; k++) {
		dp[l][r] = min(dp[l][r], dfs(l, k) + dfs(k + 1, r));
	}
	return dp[l][r];
}
int main() {
	cin >> a;
	n = a.size();
	a = " "  + a;
	memset(dp, -1, sizeof(dp));
	cout << dfs(1, n) << endl;
	return 0;
}
