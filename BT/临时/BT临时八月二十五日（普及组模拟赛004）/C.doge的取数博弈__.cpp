#include <deque>
#include <iostream>
#include <algorithm>
using namespace std;


int n;
int a[550], sum[550];
int dp[501][501];
int dfs(int x, int y) {
	if (x == y) return 0;
	int ans = 0;
	for (int i = x + 1; i <= y - 1; i++) {
		int l, r;
		l = sum[i - 1] - sum[x - 1];
		r = sum[y] - sum[i];
		if (l > r) {
			ans = max(ans, l + dfs(i + 1, y));
		} else if (r > l) {
			ans = max(ans, r + dfs(x, i - 1));
		} else {
			ans = max({ans, l + dfs(i + 1, y), r + dfs(x, i - 1)});
		}
	}
	return ans;
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		sum[i] = sum[i - 1] + a[i];
	}
	cout << dfs(1, n) << endl;
	return 0;
}
